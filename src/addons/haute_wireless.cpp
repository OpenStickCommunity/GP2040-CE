/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "addons/haute_wireless.h"
#include "addons/haute_ble.h"

#if HAUTE_WIRELESS_ENABLED

#include "drivermanager.h"
#include "storagemanager.h"
#include "tusb.h"

#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "hardware/watchdog.h"
#include "pico/time.h"
#include "pico/unique_id.h"

#define HAUTE_POWER_ON_HOLD_MS 800
#define HAUTE_POWER_OFF_HOLD_MS 3000    // Turbo alone
#define HAUTE_WAKE_HOLD_MS 600       // HOME
#define HAUTE_IDLE_OFF_MS (15 * 60 * 1000)
#define HAUTE_POWER_CHECK_MS 200
#define HAUTE_BATTERY_EMPTY 2154    // about 3.47 V through a 1:2 divider
#define HAUTE_BATTERY_EMPTY_CHECKS 10

static bool pairing = false;
volatile uint16_t HauteWirelessAddon::battery = 0;

static inline void pause() {
    busy_wait_at_least_cycles(16);
}

static void __no_inline_not_in_flash_func(radioOut)(uint8_t value) {
    for (uint8_t bit = 0; bit < 8; bit++, value <<= 1) {
        gpio_put(HAUTE_PIN_RADIO_CLK, 0);
        gpio_put(HAUTE_PIN_RADIO_DATA, value & 0x80);
        pause();
        gpio_put(HAUTE_PIN_RADIO_CLK, 1);
        pause();
    }
    gpio_put(HAUTE_PIN_RADIO_CLK, 0);
}

static uint8_t __no_inline_not_in_flash_func(radioIn)() {
    uint8_t value = 0;
    for (uint8_t bit = 0; bit < 8; bit++) {
        gpio_put(HAUTE_PIN_RADIO_CLK, 0);
        pause();
        gpio_put(HAUTE_PIN_RADIO_CLK, 1);
        pause();
        value = (value << 1) | (gpio_get(HAUTE_PIN_RADIO_DATA) ? 1 : 0);
    }
    gpio_put(HAUTE_PIN_RADIO_CLK, 0);
    return value;
}

// Three wire bus: clock, one data line for both directions, select. MSB first.
class HauteBitBangBus : public HauteRadioBus {
public:
    void setup() {
        for (uint8_t pin : {HAUTE_PIN_RADIO_CS, HAUTE_PIN_RADIO_CLK, HAUTE_PIN_RADIO_DATA}) {
            gpio_init(pin);
            gpio_put(pin, pin == HAUTE_PIN_RADIO_CS);
            gpio_set_dir(pin, GPIO_OUT);
        }
        gpio_pull_up(HAUTE_PIN_RADIO_DATA);
    }

    virtual void command(uint8_t cmd) {
        select();
        radioOut(cmd);
        deselect();
    }

    virtual void write(uint8_t cmd, const uint8_t * data, uint8_t length) {
        select();
        radioOut(cmd);
        while (length--)
            radioOut(*data++);
        deselect();
    }

    virtual void read(uint8_t cmd, uint8_t * data, uint8_t length) {
        select();
        radioOut(cmd);
        gpio_set_dir(HAUTE_PIN_RADIO_DATA, GPIO_IN);
        while (length--)
            *data++ = radioIn();
        gpio_put(HAUTE_PIN_RADIO_DATA, 1);
        gpio_set_dir(HAUTE_PIN_RADIO_DATA, GPIO_OUT);
        deselect();
    }

    virtual void delayUs(uint32_t us) { busy_wait_us_32(us); }

private:
    void select() {
        gpio_put(HAUTE_PIN_RADIO_CS, 0);
        gpio_put(HAUTE_PIN_RADIO_CLK, 0);
        pause();
    }

    void deselect() {
        gpio_put(HAUTE_PIN_RADIO_CLK, 0);
        pause();
        gpio_put(HAUTE_PIN_RADIO_CS, 1);
        pause();
    }
};

static HauteBitBangBus bus;
static HauteLink radioLink(bus);

static void buttonInput(uint8_t pin) {
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_IN);
    gpio_pull_up(pin);
}

bool HautePower::usbPower() {
    return gpio_get(HAUTE_PIN_USB_POWER);
}

bool HautePower::pairingRequested() {
    return pairing;
}

void HautePower::boot() {
    const bool restarted = watchdog_caused_reboot();

    gpio_init(HAUTE_PIN_USB_POWER);
    gpio_set_dir(HAUTE_PIN_USB_POWER, GPIO_IN);
    gpio_set_pulls(HAUTE_PIN_USB_POWER, false, true);

    gpio_init(HAUTE_PIN_POWER_HOLD);
    gpio_put(HAUTE_PIN_POWER_HOLD, restarted);
    gpio_set_dir(HAUTE_PIN_POWER_HOLD, GPIO_OUT);

    for (uint8_t pin : {HAUTE_PIN_HOME, HAUTE_PIN_PAIR_TURBO, HAUTE_PIN_PAIR_MINUS, HAUTE_PIN_PAIR_CAPTURE})
        buttonInput(pin);
    busy_wait_ms(2);

    bool on = restarted || usbPower();
    if (!on) {
        // On battery the board only has power while HOME is down, so a short press starts nothing
        const uint32_t start = to_ms_since_boot(get_absolute_time());
        while (!gpio_get(HAUTE_PIN_HOME) && !on)
            on = usbPower() || to_ms_since_boot(get_absolute_time()) - start >= HAUTE_POWER_ON_HOLD_MS;
    }
    if (on)
        gpio_put(HAUTE_PIN_POWER_HOLD, 1);

    pairing = !restarted && !gpio_get(HAUTE_PIN_HOME) && !gpio_get(HAUTE_PIN_PAIR_TURBO) &&
              (!gpio_get(HAUTE_PIN_PAIR_MINUS) || !gpio_get(HAUTE_PIN_PAIR_CAPTURE));
}

void HautePower::off() {
    HauteBle::stop();
    radioLink.stop();
    gpio_put(HAUTE_PIN_STATUS_LIGHT, 1);
#ifdef ST7789_PIN_BL
    gpio_init(ST7789_PIN_BL);
    gpio_put(ST7789_PIN_BL, ST7789_BL_ACTIVE_LOW);
    gpio_set_dir(ST7789_PIN_BL, GPIO_OUT);
#endif
    gpio_put(HAUTE_PIN_POWER_HOLD, 0);
    // The power goes away here, or when HOME is released. Start again if USB is plugged in meanwhile.
    while (!usbPower())
        busy_wait_ms(1);
    watchdog_reboot(0, 0, 10);
    while (true)
        tight_loop_contents();
}

// 12 bits each, up is positive
static void packStick(uint8_t * out, uint16_t x16, uint16_t y16) {
    const uint16_t x = x16 >> 4, y = 0xFFF - (y16 >> 4);
    out[0] = x;
    out[1] = x >> 8 | (y & 0x0F) << 4;
    out[2] = y >> 4;
}

bool HauteWirelessAddon::available() {
    return true;
}

static bool isPairing() { return radioLink.isPairing() || HauteBle::isPairing(); }
static bool isLinked() { return radioLink.getState() == HauteLink::LINKED || HauteBle::isLinked(); }
static bool isSearching() { return radioLink.getState() == HauteLink::SEARCHING || (HauteBle::isRunning() && !HauteBle::isLinked()); }

HauteWirelessStatus HauteWirelessAddon::getStatus() {
    // Usual curve of a lithium battery, assumes the 1:2 divider
    static const struct { uint16_t mv; uint8_t percent; } curve[] = {
        {3470, 0}, {3600, 8}, {3700, 25}, {3750, 38}, {3800, 50}, {3850, 60}, {3900, 68}, {4000, 82}, {4100, 94}, {4170, 100}
    };
    const uint32_t mv = battery * 6600 / 4095;
    uint8_t percent = mv >= 4170 ? 100 : 0;
    for (size_t i = 1; i < sizeof(curve) / sizeof(curve[0]); i++) {
        if (mv >= curve[i - 1].mv && mv < curve[i].mv)
            percent = curve[i - 1].percent + (mv - curve[i - 1].mv) * (curve[i].percent - curve[i - 1].percent) / (curve[i].mv - curve[i - 1].mv);
    }

    const bool usbPower = HautePower::usbPower();
    HauteWirelessStatus status;
    status.pairing = isPairing();
    status.linked = isLinked();
    status.usb = usbPower && tud_ready();
    status.charging = usbPower;
    status.battery = percent;
    return status;
}

void HauteWirelessAddon::setup() {
    gpio_init(HAUTE_PIN_STATUS_LIGHT);
    adc_gpio_init(HAUTE_PIN_BATTERY);
    readBattery();

    lastActive = to_ms_since_boot(get_absolute_time());
}

void HauteWirelessAddon::postprocess(bool sent) {
    Gamepad * gamepad = Storage::getInstance().GetGamepad();
    const uint32_t now = to_ms_since_boot(get_absolute_time());

    const Mask_t turbo = Mask_t{1} << HAUTE_PIN_PAIR_TURBO;
    updatePower(now, gamepad->debouncedGpio != 0, (gamepad->debouncedGpio & ~turbo) != 0);
    updateLight(now);

    const uint32_t mode = DriverManager::getInstance().getInputMode();
    if (radio == NOT_STARTED) {
        if (mode == INPUT_MODE_SWITCH2_PRO) {
            radio = HauteBle::begin() ? BLUETOOTH : NO_RADIO;
        } else {
            pico_unique_board_id_t id;
            pico_get_unique_board_id(&id);
            uint8_t address[HAUTE_ADDRESS_SIZE];
            HauteLink::addressFromChipId(id.id, address);
            bus.setup();
            radio = radioLink.begin(address, HautePower::pairingRequested(), time_us_32()) ? RECEIVER : NO_RADIO;
        }
    }

    // A console or computer on the cable takes over. Pulling the cable only looks like a
    // suspend, so tud_mounted() alone would stay true.
    const bool cableActive = tud_ready() && HautePower::usbPower();
    if (radio == BLUETOOTH)
        processBluetooth(cableActive);
    else if (radio == RECEIVER)
        processReceiver(cableActive);
}

void HauteWirelessAddon::processBluetooth(bool cableActive) {
    HauteWirelessOptions & options = Storage::getInstance().getAddonOptions().hauteWirelessOptions;
    if (cableActive && !HautePower::pairingRequested()) {
        HauteBle::stop();
        return;
    }
    if (!HauteBle::isRunning()) {
        const bool bonded = options.has_bluetoothBond && options.bluetoothBond.size == HauteBle::BOND_SIZE;
        // Pairing was asked for once, so only the first start uses it
        static bool pairNow = HautePower::pairingRequested();
        HauteBle::start(bonded && !pairNow ? options.bluetoothBond.bytes : nullptr);
        pairNow = false;
    }

    Gamepad * gamepad = Storage::getInstance().GetGamepad();
    HauteBle::Input in = {{0, 0, 0}, {0}};
    if (gamepad->pressedB1()) in.buttons[0] |= 0x01;
    if (gamepad->pressedB2()) in.buttons[0] |= 0x02;
    if (gamepad->pressedB3()) in.buttons[0] |= 0x04;
    if (gamepad->pressedB4()) in.buttons[0] |= 0x08;
    if (gamepad->pressedR1()) in.buttons[0] |= 0x10;
    if (gamepad->pressedR2()) in.buttons[0] |= 0x20;
    if (gamepad->pressedS2()) in.buttons[0] |= 0x40;
    if (gamepad->pressedR3()) in.buttons[0] |= 0x80;
    if (gamepad->pressedDown()) in.buttons[1] |= 0x01;
    if (gamepad->pressedRight()) in.buttons[1] |= 0x02;
    if (gamepad->pressedLeft()) in.buttons[1] |= 0x04;
    if (gamepad->pressedUp()) in.buttons[1] |= 0x08;
    if (gamepad->pressedL1()) in.buttons[1] |= 0x10;
    if (gamepad->pressedL2()) in.buttons[1] |= 0x20;
    if (gamepad->pressedS1()) in.buttons[1] |= 0x40;
    if (gamepad->pressedL3()) in.buttons[1] |= 0x80;
    if (gamepad->pressedA1()) in.buttons[2] |= 0x01;
    if (gamepad->pressedA2()) in.buttons[2] |= 0x02;
    if (gamepad->pressedE2()) in.buttons[2] |= 0x04;
    if (gamepad->pressedE1()) in.buttons[2] |= 0x08;
    if (gamepad->pressedA3()) in.buttons[2] |= 0x10;
    packStick(in.sticks, gamepad->state.lx, gamepad->state.ly);
    packStick(in.sticks + 3, gamepad->state.rx, gamepad->state.ry);
    HauteBle::setInput(in);

    // Holding HOME wakes a console that went to sleep. Only if it was already gone when HOME was pressed,
    // because the same button opens the menu that puts it to sleep.
    const uint32_t now = to_ms_since_boot(get_absolute_time());
    const bool home = gamepad->pressedA1();
    if (home && !homeWasDown) {
        homeDownAt = now;
        homeCanWake = !HauteBle::isLinked();
    } else if (home && homeCanWake && now - homeDownAt >= HAUTE_WAKE_HOLD_MS) {
        HauteBle::wake();
        homeCanWake = false;
    }
    homeWasDown = home;

    if (HauteBle::takeNewBond(options.bluetoothBond.bytes)) {
        options.bluetoothBond.size = HauteBle::BOND_SIZE;
        options.has_bluetoothBond = true;
        Storage::getInstance().getAddonOptions().has_hauteWirelessOptions = true;
        Storage::getInstance().save(true);
    }
}

void HauteWirelessAddon::processReceiver(bool cableActive) {
    Gamepad * gamepad = Storage::getInstance().GetGamepad();
    if (cableActive && !radioLink.isPairing()) {
        radioLink.stop();
        return;
    }
    if (radioLink.getState() == HauteLink::OFF)
        radioLink.startSearching(time_us_32());

    // The receiver restarts itself in the mode it is told. It only knows the modes up to
    // Switch Pro, so newer ones go out as the plain Switch controller.
    const uint32_t mode = DriverManager::getInstance().getInputMode();

    HauteInputs in;
    in.mode = mode <= INPUT_MODE_SWITCH_PRO ? mode : INPUT_MODE_SWITCH;
    in.dpad = gamepad->state.dpad;
    in.buttons = gamepad->state.buttons;
    in.aux = gamepad->state.aux;
    in.lx = gamepad->state.lx;
    in.ly = gamepad->state.ly;
    in.rx = gamepad->state.rx;
    in.ry = gamepad->state.ry;
    in.pins = (uint32_t)gamepad->debouncedGpio;
    in.battery = battery;
    radioLink.process(in, time_us_32());
}

void HauteWirelessAddon::readBattery() {
    const uint previous = adc_get_selected_input();
    adc_select_input(HAUTE_PIN_BATTERY - ADC_BASE_PIN);
    uint32_t sum = 0;
    for (uint8_t i = 0; i < 16; i++)
        sum += adc_read();
    adc_select_input(previous);
    battery = sum / 16;
}

void HauteWirelessAddon::updatePower(uint32_t now, bool active, bool otherButtons) {
    if (active)
        lastActive = now;

    // Holding Turbo alone switches off. With another button it sets turbo, and while
    // switching on it is part of the pairing buttons, so it has to be let go first.
    const bool turbo = !gpio_get(HAUTE_PIN_PAIR_TURBO);
    if (!turbo)
        turboReleased = true;
    if (!turbo || otherButtons)
        turboSince = now;

    if (now - lastPowerCheck < HAUTE_POWER_CHECK_MS)
        return;
    lastPowerCheck = now;
    readBattery();

    if (HautePower::usbPower()) {
        lowBatteryCount = 0;
        lastActive = turboSince = now;
        batteryPowered = false;
        return;
    }
    if (!batteryPowered) {
        gpio_put(HAUTE_PIN_POWER_HOLD, 1);
        batteryPowered = true;
        return;
    }

    lowBatteryCount = battery < HAUTE_BATTERY_EMPTY ? lowBatteryCount + 1 : 0;
    if (lowBatteryCount >= HAUTE_BATTERY_EMPTY_CHECKS ||
        now - lastActive >= HAUTE_IDLE_OFF_MS ||
        (turbo && turboReleased && now - turboSince >= HAUTE_POWER_OFF_HOLD_MS))
        HautePower::off();
}

// The charger drives the same light, so it is only ours without USB power. Low is on.
void HauteWirelessAddon::updateLight(uint32_t now) {
    uint8_t next;
    if (HautePower::usbPower()) next = 2;
    else if (isPairing()) next = (now / 100) & 1;
    else if (isSearching()) next = (now / 400) & 1;
    else next = 1;
    if (next == light)
        return;
    light = next;
    if (light == 2) {
        gpio_set_dir(HAUTE_PIN_STATUS_LIGHT, GPIO_IN);
        gpio_pull_up(HAUTE_PIN_STATUS_LIGHT);
    } else {
        gpio_put(HAUTE_PIN_STATUS_LIGHT, light);
        gpio_set_dir(HAUTE_PIN_STATUS_LIGHT, GPIO_OUT);
    }
}

#else

void HautePower::boot() {}
void HautePower::off() {}
bool HautePower::usbPower() { return true; }
bool HautePower::pairingRequested() { return false; }
bool HauteWirelessAddon::available() { return false; }
void HauteWirelessAddon::setup() {}
void HauteWirelessAddon::postprocess(bool sent) {}

#endif
