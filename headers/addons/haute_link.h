/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * 2.4 GHz link to the Haute42 receiver (HR10), controller side.
 */

#ifndef _HauteLink_H
#define _HauteLink_H

#include <stdint.h>
#include <string.h>

#define HAUTE_PACKET_SIZE 32
#define HAUTE_ADDRESS_SIZE 5
#define HAUTE_MODEL 0x5A

class HauteRadioBus {
public:
    virtual ~HauteRadioBus() {}
    virtual void command(uint8_t cmd) = 0;
    virtual void write(uint8_t cmd, const uint8_t * data, uint8_t length) = 0;
    virtual void read(uint8_t cmd, uint8_t * data, uint8_t length) = 0;
    virtual void delayUs(uint32_t us) = 0;
};

struct HauteInputs {
    uint8_t mode;
    uint8_t dpad;
    uint32_t buttons;
    uint16_t aux;
    uint16_t lx, ly, rx, ry;
    uint32_t pins;
    uint16_t battery;
};

class HauteLink {
public:
    enum State : uint8_t { OFF, PAIR_REQUEST, PAIR_LISTEN, SEARCHING, LINKED };

    explicit HauteLink(HauteRadioBus & bus) : radio(bus) {}

    // The address comes from the chip id, so a receiver paired with the stock firmware still knows it
    static void addressFromChipId(const uint8_t id[8], uint8_t address[HAUTE_ADDRESS_SIZE]) {
        address[0] = id[0] ^ id[7];
        address[1] = id[1] ^ id[6];
        address[2] = id[2] ^ id[5];
        address[3] = id[3];
        address[4] = id[4];
    }

    static void addChecksums(uint8_t * p) {
        p[28] = p[29] = 0;
        for (uint8_t i = 0; i < 12; i++) {
            p[28] ^= p[i];
            p[29] += p[i];
        }
    }

    static bool checksumsMatch(const uint8_t * p) {
        uint8_t copy[HAUTE_PACKET_SIZE];
        memcpy(copy, p, sizeof(copy));
        addChecksums(copy);
        return p[0] == 0x55 && copy[28] == p[28] && copy[29] == p[29];
    }

    static void buildInputPacket(const HauteInputs & in, uint8_t * p) {
        memset(p, 0, HAUTE_PACKET_SIZE);
        p[0] = 0x55;
        p[1] = in.mode;
        p[2] = HAUTE_MODEL;
        p[3] = in.dpad;
        put32(&p[4], in.buttons);
        put16(&p[8], in.lx);
        put16(&p[10], in.ly);
        put16(&p[12], in.rx);
        put16(&p[14], in.ry);
        put16(&p[16], in.aux);
        put32(&p[18], in.pins);
        put16(&p[26], in.battery);
        addChecksums(p);
        p[30] = 0xCC;
        p[31] = 0x33;
    }

    static void buildPairPacket(uint8_t mode, const uint8_t address[HAUTE_ADDRESS_SIZE], uint8_t * p) {
        static const uint8_t marker[4] = {0x5A, 0xA5, 0xAA, 0x55};
        memset(p, 0, HAUTE_PACKET_SIZE);
        p[0] = 0x55;
        p[1] = mode;
        p[2] = HAUTE_MODEL | 0x80;
        memcpy(&p[3], marker, sizeof(marker));
        memcpy(&p[7], address, HAUTE_ADDRESS_SIZE);
        addChecksums(p);
        p[30] = 0xCC;
        p[31] = 0x33;
    }

    // Returns false if the radio does not answer
    bool begin(const uint8_t address[HAUTE_ADDRESS_SIZE], bool pair, uint32_t now) {
        memcpy(ownAddress, address, HAUTE_ADDRESS_SIZE);
        state = OFF;
        bool found = false;
        for (uint8_t attempt = 0; attempt < 10 && !found; attempt++) {
            radio.command(CMD_WAKE);
            set(CMD_RADIO_OFF, 0x00);
            set(0x22, 0x01);
            set(0x21, 0x81);
            set(0x2F, 0xB0);
            set(0x20, CONFIG_RECEIVE);
            radio.delayUs(100);
            uint8_t value = 0;
            radio.read(0x00, &value, 1);
            found = (value == CONFIG_RECEIVE);
        }
        if (!found)
            return false;

        set(CMD_RADIO_OFF, 0x00);
        radio.command(CMD_WAKE);
        radio.delayUs(100);
        set(0x3C, 0x00);            // no dynamic payload length
        set(0x3D, 0x00);
        set(0x31, HAUTE_PACKET_SIZE);
        set(0x32, HAUTE_PACKET_SIZE);
        set(0x23, 0x03);            // 5 byte addresses
        set(0x21, 0x01);            // automatic acknowledge
        set(0x22, 0x01);
        set(0x24, 0x13);            // 3 retries, 500 us apart
        set(0x26, 0x0F);            // 2 Mbps, full power
        set(0x27, 0xFF);
        if (pair)
            startPairing(now);
        else
            startSearching(now);
        return true;
    }

    void startPairing(uint32_t now) {
        static const uint8_t shared[HAUTE_ADDRESS_SIZE] = {0x6A, 0xC3, 0xB7, 0xC6, 0x29};
        pairStarted = now;
        requestPairing(shared, now);
    }

    void startSearching(uint32_t now) {
        setAddress(ownAddress);
        channel = 0;
        applyChannel();
        enter(SEARCHING, now);
    }

    void stop() {
        if (state != OFF)
            set(CMD_RADIO_OFF, 0x00);
        state = OFF;
        sending = false;
    }

    // Call as often as possible, now is in microseconds and may wrap
    void process(const HauteInputs & in, uint32_t now) {
        switch (state) {
            case PAIR_REQUEST:
                if (now - pairStarted >= PAIR_TIMEOUT_US) {
                    startSearching(now);
                    break;
                }
                if (finishSend(now))
                    heard = true;
                // The receiver stops acknowledging when it gets ready to reply, so stay on
                // this channel once it has heard anything here
                if (acked >= 5 || (heard && failed >= 2)) {
                    listen();
                    enter(PAIR_LISTEN, now);
                    break;
                }
                if (failed >= 4)
                    nextChannel();
                if (!sending && now - lastSend >= PAIR_INTERVAL_US) {
                    uint8_t packet[HAUTE_PACKET_SIZE];
                    buildPairPacket(in.mode, ownAddress, packet);
                    send(packet, now);
                }
                break;

            case PAIR_LISTEN:
                processPairReply(now);
                break;

            case SEARCHING:
            case LINKED:
                if (finishSend(now)) {
                    if (state == SEARCHING && acked >= 10)
                        enter(LINKED, now);
                } else if (state == LINKED && failed >= 20) {
                    nextChannel();
                    enter(SEARCHING, now);
                } else if (state == SEARCHING && failed >= 8) {
                    nextChannel();
                }
                sendInputs(in, now);
                break;

            default:
                break;
        }
    }

    State getState() const { return state; }
    bool isPairing() const { return state == PAIR_REQUEST || state == PAIR_LISTEN; }

private:
    static const uint8_t CMD_WAKE = 0x74;
    static const uint8_t CMD_RADIO_ON = 0x70;
    static const uint8_t CMD_RADIO_OFF = 0x71;
    static const uint8_t CONFIG_IDLE = 0x79;
    static const uint8_t CONFIG_SEND = 0x7A;
    static const uint8_t CONFIG_RECEIVE = 0x7B;

    static const uint32_t STATUS_WAIT_US = 200;       // a packet plus its acknowledge takes longer than this
    static const uint32_t SEND_TIMEOUT_US = 6000;
    static const uint32_t SEND_INTERVAL_US = 1000;
    static const uint32_t PAIR_INTERVAL_US = 3000;
    static const uint32_t PAIR_POLL_US = 1000;
    static const uint32_t PAIR_QUIET_US = 400000;     // the receiver has moved on after this much silence
    static const uint32_t PAIR_REPLY_US = 3000000;
    static const uint32_t PAIR_TIMEOUT_US = 60000000;

    static void put16(uint8_t * p, uint16_t v) { p[0] = v >> 8; p[1] = v & 0xFF; }
    static void put32(uint8_t * p, uint32_t v) { put16(p, v >> 16); put16(p + 2, v & 0xFFFF); }

    void set(uint8_t cmd, uint8_t value) { radio.write(cmd, &value, 1); }

    void setAddress(const uint8_t * address) {
        set(CMD_RADIO_OFF, 0x00);
        radio.write(0x30, address, HAUTE_ADDRESS_SIZE);
        radio.write(0x2A, address, HAUTE_ADDRESS_SIZE);
    }

    void applyChannel() {
        static const uint8_t channels[4] = {0x1C, 0x0E, 0x37, 0x08};
        set(CMD_RADIO_OFF, 0x00);
        set(0x25, channels[channel]);
        set(0xE1, 0xFF);
        set(0xE2, 0xFF);
        set(CMD_RADIO_ON, 0x00);
        sending = false;
        acked = failed = 0;
    }

    void nextChannel() {
        channel = (channel + 1) & 3;
        applyChannel();
    }

    void requestPairing(const uint8_t * shared, uint32_t now) {
        set(CMD_RADIO_OFF, 0x00);
        set(0x20, CONFIG_IDLE);
        radio.delayUs(50);
        setAddress(shared);
        set(0x27, 0x7F);
        set(0x20, CONFIG_RECEIVE);
        channel = 0;
        applyChannel();
        enter(PAIR_REQUEST, now);
    }

    void enter(State next, uint32_t now) {
        state = next;
        stateStarted = now;
        gotReply = false;
        heard = false;
        acked = failed = 0;
    }

    void send(const uint8_t * packet, uint32_t now) {
        set(CMD_RADIO_OFF, 0x00);
        set(0xE1, 0xFF);
        set(0x20, CONFIG_SEND);
        radio.write(0xA0, packet, HAUTE_PACKET_SIZE);
        set(CMD_RADIO_ON, 0x00);
        sending = true;
        lastSend = lastStatus = now;
    }

    // Returns true when a packet was just acknowledged
    bool finishSend(uint32_t now) {
        if (!sending || now - lastStatus < STATUS_WAIT_US)
            return false;
        lastStatus = now;
        uint8_t status = 0;
        radio.read(0x07, &status, 1);
        const bool timeout = now - lastSend >= SEND_TIMEOUT_US;
        if (!(status & 0x30) && !timeout)
            return false;
        set(CMD_RADIO_OFF, 0x00);
        set(0x27, status);
        sending = false;
        if ((status & 0x20) && !(status & 0x10)) {
            failed = 0;
            if (acked < 255) acked++;
            return true;
        }
        set(0xE1, 0xFF);
        acked = 0;
        if (failed < 255) failed++;
        return false;
    }

    void sendInputs(const HauteInputs & in, uint32_t now) {
        if (sending || now - lastSend < SEND_INTERVAL_US)
            return;
        uint8_t packet[HAUTE_PACKET_SIZE];
        buildInputPacket(in, packet);
        send(packet, now);
    }

    void listen() {
        radio.command(CMD_WAKE);
        set(CMD_RADIO_OFF, 0x00);
        set(0x27, 0x7F);
        set(0xE2, 0xFF);
        set(0xE1, 0xFF);
        set(0x20, CONFIG_RECEIVE);
        set(CMD_RADIO_ON, 0x00);
    }

    bool receive(uint8_t * packet) {
        uint8_t status = 0;
        radio.read(0x07, &status, 1);
        if (!(status & 0x40))
            return false;
        set(CMD_RADIO_OFF, 0x00);
        set(0x27, status);
        radio.read(0x61, packet, HAUTE_PACKET_SIZE);
        set(0xE2, 0xFF);
        set(CMD_RADIO_ON, 0x00);
        return checksumsMatch(packet);
    }

    void processPairReply(uint32_t now) {
        if (now - lastStatus < PAIR_POLL_US)
            return;
        lastStatus = now;
        uint8_t packet[HAUTE_PACKET_SIZE];
        if (receive(packet) && packet[2] == HAUTE_MODEL && packet[3] == (uint8_t)~HAUTE_MODEL) {
            gotReply = true;
            lastReply = now;
        }
        if (gotReply) {
            if (now - lastReply >= PAIR_QUIET_US)
                startSearching(now);
        } else if (now - stateStarted >= PAIR_REPLY_US) {
            const uint32_t started = pairStarted;
            startPairing(now);
            pairStarted = started;
        }
    }

    HauteRadioBus & radio;
    uint8_t ownAddress[HAUTE_ADDRESS_SIZE] = {0};
    State state = OFF;
    uint8_t channel = 0;
    uint8_t acked = 0;
    uint8_t failed = 0;
    bool sending = false;
    bool gotReply = false;
    bool heard = false;
    uint32_t lastSend = 0;
    uint32_t lastStatus = 0;
    uint32_t lastReply = 0;
    uint32_t stateStarted = 0;
    uint32_t pairStarted = 0;
};

#endif  // _HauteLink_H
