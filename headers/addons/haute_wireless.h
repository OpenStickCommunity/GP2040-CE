/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _HauteWireless_H
#define _HauteWireless_H

#include "gpaddon.h"
#include "addons/haute_link.h"

// The board config turns this on, together with its HAUTE_PIN_... pins
#ifndef HAUTE_WIRELESS_ENABLED
#define HAUTE_WIRELESS_ENABLED 0
#endif

#define HauteWirelessName "HauteWireless"

// Battery power. The board switches itself off unless the hold pin stays high.
class HautePower {
public:
    static void boot();
    static void off();                  // does not return
    static bool usbPower();
    static bool pairingRequested();     // Turbo + S1 (or A2) + A1 held while starting
};

struct HauteWirelessStatus {
    bool usb, linked, pairing, charging;
    uint8_t battery;
};

class HauteWirelessAddon : public GPAddon {
public:
    static HauteWirelessStatus getStatus();
    virtual bool available();
    virtual void setup();
    virtual void process() {}
    virtual void preprocess() {}
    virtual void postprocess(bool sent);
    virtual void reinit() {}
    virtual std::string name() { return HauteWirelessName; }
private:
    void updatePower(uint32_t now, bool active, bool otherButtons);
    void updateLight(uint32_t now);
    void readBattery();
    void processBluetooth(bool cableActive);
    void processReceiver(bool cableActive);

    enum : uint8_t { NOT_STARTED, NO_RADIO, RECEIVER, BLUETOOTH } radio = NOT_STARTED;
    bool homeWasDown = true;        // the press that switched us on
    bool homeCanWake = false;
    uint32_t homeDownAt = 0;
    bool turboReleased = false;
    bool batteryPowered = false;
    uint8_t lowBatteryCount = 0;
    static volatile uint16_t battery;
    uint32_t turboSince = 0;
    uint32_t lastActive = 0;
    uint32_t lastPowerCheck = 0;
    uint8_t light = 0xFF;
};

#endif  // _HauteWireless_H
