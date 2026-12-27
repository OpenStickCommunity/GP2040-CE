/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _STEAMCONTROLLERHOST_H_
#define _STEAMCONTROLLERHOST_H_

#include "hosts/ControllerHost.h"

//
// Shared by both Steam Controllers. Their receivers have one interface per
// controller; the host follows whichever one sends input. Out of the box the
// controllers act as a mouse and keyboard, which has to be switched off
// repeatedly.
//
class SteamHostBase : public ControllerHost {
public:
    virtual bool claims(uint8_t dev_addr, uint8_t instance) { return dev_addr == _dev_addr; }
    virtual void process_instance(uint8_t instance, uint8_t const* report, uint16_t len);
    virtual void process(uint8_t const* report, uint16_t len) { decode(report, len); }
    virtual void update();
protected:
    static constexpr uint8_t FEATURE_SIZE = 64;
    static constexpr uint32_t MAINTENANCE_INTERVAL_MS = 3000;
    static constexpr uint32_t CONFIGURE_INTERVAL_MS = 20;      // time for one transfer to finish

    virtual bool decode(uint8_t const* report, uint16_t len) = 0;
    // Sends one configuration packet. Returns true when all of them are sent.
    virtual bool configure() = 0;

    bool sendFeature(uint8_t reportId);

    uint32_t _lastInput = 0;
    uint32_t _lastConfigure = 0;
    bool _configured = false;

    // Used by control transfers that finish after update() returns
    uint8_t _feature[FEATURE_SIZE];
};

class SteamControllerHost : public SteamHostBase {
protected:
    virtual bool decode(uint8_t const* report, uint16_t len);
    virtual bool configure();
private:
    bool _mappingsCleared = false;
};

class SteamController2Host : public SteamHostBase {
public:
    virtual void update();
protected:
    virtual bool decode(uint8_t const* report, uint16_t len);
    virtual bool configure();
private:
    uint32_t _lastRumble = 0;
    Rumble _shownRumble;
};

#endif // _STEAMCONTROLLERHOST_H_
