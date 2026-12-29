/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "addons/haute_ble.h"

#include "addons/haute_wireless.h"

#if HAUTE_WIRELESS_ENABLED

#include <cstring>

#include "addons/haute_ble/ci24.h"
#include "addons/haute_ble/ble_long.h"
#include "addons/haute_ble/switch2.h"

#include "hardware/irq.h"
#include "hardware/timer.h"
#include "pico/rand.h"

using namespace ci24;

// All in us. Measured on the HauteBox One at 150 MHz, the console takes an answer that is up to 3 us off.
static const uint32_t RX_DELAY = 4;             // from the end of a packet until it is noticed
static const uint32_t TX_DELAY = 166;           // from "send" to the first bit
static const uint32_t TX_DELAY_FAST = 167;      // the same at 2 Mbps
static const uint32_t RX_START = 170;           // from "receive" until the radio hears something
static const uint32_t LISTEN_LEAD = 450;        // wake up this long before a packet is expected
static const uint32_t SEND_LEAD = 750;          // read the buttons this long before sending
static const uint32_t IDLE_REPORT = 80000;      // without news, one report about this often
static const uint32_t MISSED_MOST = 400;
static const uint8_t ADV_CHANNEL = 37;

static ble::Switch2 controller;
static ble::Link blelink(controller);
static ble::LongPacket longer;
static ble::Event event;

static enum : uint8_t { STOPPED, ADVERTISING, LISTEN, SEND } state = STOPPED;
static int alarmNumber = -1;
static uint8_t mac[6], linkAccess[4], advertisement[24];
static uint32_t anchor, missed;
static uint8_t pieceSync[4]; static uint16_t pieceOver;
static bool afterSend, fastNow, freshPairing, wakeUp, bondReady;
static HauteBle::Stats stats;

static HauteBle::Input current = {{0, 0, 0}, {0x00, 0x08, 0x80, 0x00, 0x08, 0x80}};
static uint8_t tapped[3];                       // newly pressed since the last report, so a short tap is not lost

static inline int32_t until(uint32_t t) { return (int32_t)(t - time_us_32()); }
static inline void __not_in_flash_func(waitUntil)(uint32_t t) { while (until(t) > 0) tight_loop_contents(); }

static void readInput(uint8_t out[9]) {
    memcpy(out, current.buttons, 3);
    memcpy(out + 3, current.sticks, 6);
    uint8_t extra[3];
    for (uint8_t i = 0; i < 3; i++)
        extra[i] = tapped[i] & ~out[i];
    // Down 1, up 8, right 2, left 4: a tap must not add the opposite of what is held
    if (out[1] & 0x09) extra[1] &= ~0x09;
    if (out[1] & 0x06) extra[1] &= ~0x06;
    if ((extra[1] & 0x09) == 0x09) extra[1] &= ~0x09;
    if ((extra[1] & 0x06) == 0x06) extra[1] &= ~0x06;
    for (uint8_t i = 0; i < 3; i++)
        out[i] |= extra[i];
    // The pairing screen of the console asks for L + R
    if (freshPairing && controller.reports > 20 && controller.reports < 45) {
        out[0] |= 0x10;
        out[1] |= 0x10;
    }
}

static void inputTaken() {
    memset(tapped, 0, sizeof(tapped));
}

static void useAccess(uint32_t access) {
    ble::accessToRegister(access, linkAccess);
    address(linkAccess);
}

// The chip's own Bluetooth mode sends the advertisement, it leaves room for more data. The rest is done in software.
static void advertisingMode(bool on) {
    command(CE_OFF);
    set(RF_CH, ble::frequency(ADV_CHANNEL));
    if (on) {
        setBank(6, 0x55); setBank(7, 0x55); setBank(8, 0x55);
        setBank(4, 0x80 | ADV_CHANNEL);
    } else {
        setBank(4, 0);
    }
    set(CONFIG, on ? 0x0A : 0x02);
    set(RX_PW_P0, 32);
    set(STATUS, 0x70);
}

static void __no_inline_not_in_flash_func(sendNow)(const uint8_t * data, uint8_t length) {
    command(FLUSH_TX); set(STATUS, 0x70);
    write(W_PAYLOAD, data, length);
    const uint32_t t0 = time_us_32();
    command(CE_ON); irqOn();
    while (gpio_get(DATA) && time_us_32() - t0 < 1000) tight_loop_contents();
    irqOff(); command(CE_OFF);
}

// "over" = bits of the packet that are over when the radio delivers. "at" = time of the packet's first bit.
static bool __no_inline_not_in_flash_func(receiveAt)(bool fast, uint8_t channel, uint16_t over, uint32_t start, uint32_t end, uint8_t * d, uint32_t & at) {
    const uint32_t before = fast ? 24 + over / 2 : 40 + over;
    command(CE_OFF); set(CONFIG, 0x03); set(RF_CH, ble::frequency(channel)); set(RX_PW_P0, 32); command(FLUSH_RX); set(STATUS, 0x70);
    waitUntil(start - RX_START);
    command(CE_ON); irqOn();
    while (gpio_get(DATA) && until(end + before + 20) > 0) tight_loop_contents();
    const bool got = !gpio_get(DATA); const uint32_t t = time_us_32();
    irqOff(); command(CE_OFF);
    if (!got) return false;
    read(R_PAYLOAD, d, 32); set(STATUS, 0x70);
    at = t - before - RX_DELAY;
    return true;
}

static void __no_inline_not_in_flash_func(sendEvent)(const ble::Event & e, uint32_t from) {
    command(CE_OFF); set(CONFIG, 0x02); set(RF_CH, ble::frequency(e.channel)); command(FLUSH_TX); set(STATUS, 0x70);
    // One packet at a time: with more waiting, the chip starts the next one by itself as soon as one is out
    for (uint8_t i = 0; i < e.count; i++) {
        uint8_t air[36], five[5];
        const uint8_t length = ble::encode(e.channel, blelink.crcInit, e.out[i].pdu, e.out[i].length, air);
        // The first byte goes out as a fifth address byte, so the packet may be one byte longer than the radio holds
        five[0] = air[0]; memcpy(five + 1, linkAccess, 4);
        set(SETUP_AW, 3); write(0x20 | TX_ADDR, five, 5); write(W_PAYLOAD, air + 1, length - 1);
        // At 2 Mbps Bluetooth has two bytes in front of the address, the chip sends one. So it starts 4 us later.
        const uint32_t first = from + e.out[i].at, on = e.fast ? first + 4 - TX_DELAY_FAST : first - TX_DELAY;
        if (until(on) < 0) { stats.late++; break; }
        waitUntil(on);
        command(CE_ON);
        waitUntil(first + ble::airTime(e.out[i].length, e.fast) + 6);
        command(CE_OFF);
    }
    command(FLUSH_TX);
    set(SETUP_AW, 2); address(linkAccess);
}

static uint32_t prepareLater() {
    state = SEND;
    return anchor + blelink.interval - SEND_LEAD;
}

static uint32_t listenLater() {
    state = LISTEN;
    if (longer.active())
        pieceOver = longer.sync(event.channel, pieceSync);
    return anchor + (event.resync ? event.offset : blelink.interval) - LISTEN_LEAD - missed * 4;
}

static uint32_t endLink() {
    stats.lastEnd = blelink.why;
    // Look for the console again, and wake it up if needed. Not if it ended the link itself, it may be going to sleep.
    wakeUp = blelink.why != 0x13;
    stats.interval = 0;
    controller.reset();
    longer.drop();
    set(RF_SETUP, 0x05);
    state = ADVERTISING;
    return time_us_32() + 20000;
}

static bool nextEvent() {
    blelink.next(event);
    if (blelink.isEnded() || (!stats.heard && missed >= 8) || missed >= MISSED_MOST)
        return false;
    stats.events++;
    stats.interval = blelink.interval;
    if (event.fast != fastNow) {
        fastNow = event.fast;
        set(RF_SETUP, fastNow ? 0x0D : 0x05);
    }
    return true;
}

static uint32_t plan() {
    const uint32_t turns = IDLE_REPORT / (2 * blelink.interval);
    controller.maxSkip = turns > 200 ? 200 : turns;
    if (blelink.sendsNext())
        return prepareLater();
    if (!nextEvent())
        return endLink();
    return listenLater();
}

static uint32_t advertise() {
    if (controller.paired) {
        memcpy(advertisement + 14, controller.host, 6);
        advertisement[13] = wakeUp ? 0x81 : 0;
    }
    uint8_t air[40], d[32], sync[4], whitening[14] = {0};
    ble::whiten(ADV_CHANNEL, whitening, 14);
    air[0] = 0; air[1] = 6 + sizeof(advertisement);
    memcpy(air + 2, mac, 6); memcpy(air + 8, advertisement, sizeof(advertisement));
    // The connection request is 36 bytes, more than the radio holds, so the end of our own address is the sync
    for (uint8_t i = 0; i < 4; i++)
        sync[3 - i] = ble::rev8(mac[2 + i] ^ whitening[10 + i]);

    useAccess(ble::ADV_ACCESS); advertisingMode(true);
    sendNow(air, 8 + sizeof(advertisement));
    stats.adverts++;
    const uint32_t t0 = time_us_32();
    setBank(4, 0);
    address(sync); set(RX_PW_P0, 25); set(CONFIG, 0x03); command(FLUSH_RX); set(STATUS, 0x70); command(CE_ON); irqOn();
    while (gpio_get(DATA) && time_us_32() - t0 < 900) tight_loop_contents();
    const bool got = !gpio_get(DATA); const uint32_t t = time_us_32();
    irqOff(); command(CE_OFF);

    const uint32_t random = get_rand_32();
    if (got) {
        read(R_PAYLOAD, d, 25); set(STATUS, 0x70);
        ble::toAir(d, 25); ble::whiten(ADV_CHANNEL, d, 25, 14 * 8);
        for (uint8_t i = 0; i < 8; i += 4) { const uint32_t r = get_rand_32(); memcpy(blelink.randomSkd + i, &r, 4); }
        memcpy(blelink.randomIv, &random, 4);
    }
    if (!got || !blelink.start(d))
        return time_us_32() + 18000 + random % 6000;

    useAccess(blelink.access);
    advertisingMode(false);
    controller.reset(); longer.drop();
    anchor = t - RX_DELAY; missed = 0; afterSend = fastNow = false;
    stats.links++; stats.heard = 0;
    return plan();
}

static void lostOne(uint32_t expected) {
    missed++;
    anchor = expected;
}

static uint32_t listen() {
    const uint32_t expected = anchor + (event.resync ? event.offset : blelink.interval);
    const uint32_t slack = 40 + (missed > 100 ? 400 : missed * 4);
    const bool part = longer.active(), sentBefore = afterSend;
    uint32_t heardAt; uint16_t over = 256; uint8_t d[32];
    afterSend = false;

    if (until(expected + event.window + slack) < 0) {
        stats.skipped++;
        if (part) longer.fail(); else blelink.received(d, 0);
        lostOne(expected);
        return plan();
    }
    if (part) {
        over = pieceOver;
        address(pieceSync);
    }
    bool ok = receiveAt(event.fast, event.channel, over, expected - slack, expected + event.window + slack, d, heardAt);
    const int32_t off = heardAt - expected;

    if (part) {
        address(linkAccess);
        if (ok && (off > 25 || off < -25)) ok = false;
        if (!ok) longer.fail();
        else {
            const uint8_t failures = longer.failures;
            const bool whole = longer.add(event.channel, blelink.crcInit, d);
            if (longer.failures == failures && (whole || longer.active())) {
                anchor = heardAt; missed = 0; stats.heard++;
                blelink.heardPart();
            } else ok = false;
            if (whole) { blelink.received(longer.d, longer.length()); longer.drop(); }
        }
        if (!ok) lostOne(expected);
    } else {
        uint8_t length = ok ? ble::decode(event.channel, blelink.crcInit, d, 32, 0xFF) : 0;
        // A full encrypted packet does not fit. Its own check bytes tell if it is good.
        if (ok && !length && blelink.isEncrypted() && d[1] == 31 && (d[0] & 0xE3) == 2) length = 33;
        if (ok && !length && off < 40 && off > -40 && longer.begin(d)) {
            anchor = heardAt; missed = 0; stats.heard++;
            blelink.heardPart();
            if (blelink.receivedVibration(d)) longer.drop();
            return plan();
        }
        if (length) { anchor = heardAt; missed = 0; stats.heard++; }
        else lostOne(expected);
        blelink.received(d, length);
        if (sentBefore && length && blelink.lastSendWorked) stats.accepted++;
    }
    if (controller.hasLtk) { memcpy(blelink.ltk, controller.ltk, 16); blelink.hasLtk = true; }
    if (freshPairing && controller.reports > 60) { freshPairing = false; bondReady = true; }
    return plan();
}

static uint32_t send() {
    const uint32_t start = time_us_32();
    if (!nextEvent())
        return endLink();
    if (event.listen)
        return listenLater();
    anchor += blelink.interval;
    const uint32_t took = time_us_32() - start;
    if (took > stats.slowest) stats.slowest = took;
    if (took > 300) stats.slow++;
    sendEvent(event, anchor);
    stats.sent++; stats.reports = controller.reports;
    afterSend = true;
    return plan();
}

static uint32_t dueAt;
static void onAlarm(uint alarm) {
    const uint32_t behind = time_us_32() - dueAt;
    if (behind < 0x80000000 && behind > stats.behind) stats.behind = behind;
    for (uint8_t i = 0; state != STOPPED; i++) {
        const uint32_t due = state == ADVERTISING ? advertise() : state == LISTEN ? listen() : send();
        // After a long block (saving settings) many events are due at once. Let go now and then.
        const uint32_t wait = until(due) > 60 ? until(due) : i < 20 ? 0 : 60;
        dueAt = time_us_32() + wait;
        if (wait && !hardware_alarm_set_target(alarm, delayed_by_us(get_absolute_time(), wait)))
            return;
    }
}

bool HauteBle::begin() {
    if (alarmNumber < 0) {
        alarmNumber = hardware_alarm_claim_unused(false);
        if (alarmNumber < 0) return false;
    }
    controller.input = readInput;
    controller.taken = inputTaken;
    blelink.askLength = true;
    // A Switch 2 stops the setup if these are missing or smaller
    blelink.lengthRx = blelink.lengthTx = blelink.askTx = 251;
    blelink.features[0] = 0x21; blelink.features[1] = 0x01; blelink.features[2] = 0;
    return ci24::begin();
}

void HauteBle::start(const uint8_t * bond) {
    stop();
    static const uint8_t begins[14] = {23, 0xFF, 0x53, 0x05, 0x01, 0x00, 0x03, 0x7E, 0x05, 0x69, 0x20, 0x00, 0x01, 0x00};
    memset(advertisement, 0, sizeof(advertisement));
    memcpy(advertisement, begins, sizeof(begins));
    advertisement[20] = 0x0F;

    freshPairing = !bond;
    controller.hasLtk = controller.paired = blelink.hasLtk = bond;
    if (bond) {
        memcpy(mac, bond, 6);
        memcpy(controller.host, bond + 6, 6);
        memcpy(controller.ltk, bond + 12, 16);
        memcpy(blelink.ltk, controller.ltk, 16);
    } else {
        // A new address for each pairing, a console may ignore one that failed
        static const uint8_t maker[3] = {0x55, 0xE2, 0x98};
        const uint32_t random = get_rand_32();
        memcpy(mac, &random, 3); memcpy(mac + 3, maker, 3);
        // Byte 1 has to look like a preamble on the air, see advertise()
        uint8_t whitening[14] = {0}; ble::whiten(ADV_CHANNEL, whitening, 14);
        mac[1] = (((mac[2] ^ whitening[10]) & 1) ? 0x55 : 0xAA) ^ whitening[9];
    }
    memcpy(controller.address, mac, 6);
    memset(&stats, 0, sizeof(stats));
    wakeUp = bond; bondReady = false; missed = 0;
    controller.reset(); longer.drop();
    set(RF_SETUP, 0x05);

    state = ADVERTISING;
    dueAt = time_us_32() + 1000;
    hardware_alarm_set_callback(alarmNumber, onAlarm);
    irq_set_priority(hardware_alarm_get_irq_num(alarmNumber), PICO_HIGHEST_IRQ_PRIORITY);
    hardware_alarm_set_target(alarmNumber, delayed_by_us(get_absolute_time(), 1000));
}

void HauteBle::stop() {
    if (state == STOPPED) return;
    hardware_alarm_set_callback(alarmNumber, nullptr);
    state = STOPPED;
    irqOff(); command(CE_OFF);
}

bool HauteBle::isRunning() { return state != STOPPED; }
bool HauteBle::isPairing() { return state != STOPPED && freshPairing; }
bool HauteBle::isLinked() { return (state == LISTEN || state == SEND) && controller.isStreaming(); }

void HauteBle::setInput(const Input & input) {
    const uint32_t interrupts = save_and_disable_interrupts();
    for (uint8_t i = 0; i < 3; i++) tapped[i] |= input.buttons[i] & ~current.buttons[i];
    current = input;
    restore_interrupts(interrupts);
}

void HauteBle::wake() {
    if (state == ADVERTISING) wakeUp = true;
}

bool HauteBle::takeNewBond(uint8_t bond[BOND_SIZE]) {
    if (!bondReady) return false;
    bondReady = false;
    memcpy(bond, controller.address, 6);
    memcpy(bond + 6, controller.host, 6);
    memcpy(bond + 12, controller.ltk, 16);
    return true;
}

HauteBle::Stats HauteBle::getStats() { return stats; }

#else

bool HauteBle::begin() { return false; }
void HauteBle::start(const uint8_t *) {}
void HauteBle::stop() {}
bool HauteBle::isRunning() { return false; }
bool HauteBle::isPairing() { return false; }
bool HauteBle::isLinked() { return false; }
void HauteBle::setInput(const Input &) {}
void HauteBle::wake() {}
bool HauteBle::takeNewBond(uint8_t *) { return false; }
HauteBle::Stats HauteBle::getStats() { return {}; }

#endif
