/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _XBOX360HOST_H_
#define _XBOX360HOST_H_

#include "hosts/ControllerHost.h"
#include "drivers/xinput/XInputDescriptors.h"

class Xbox360Host : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
    virtual bool sendLed(uint8_t player);
    virtual bool sendRumble(const Rumble & rumble);

    void decode(const XInputReport & report);

    // What the controller was last told, so only changes are sent
    uint8_t _shownPlayer = 0;
    Rumble _shownRumble;
};

//
// Xbox 360 wireless receiver. Uses the controller in the first slot.
//
class Xbox360WirelessHost : public Xbox360Host {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
    virtual bool sendLed(uint8_t player);
    virtual bool sendRumble(const Rumble & rumble);
private:
    void setConnected(bool connected);

    bool _connected = false;
    bool _presenceRequested = false;
};

#endif // _XBOX360HOST_H_
