/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _CONTROLLERHOST_H_
#define _CONTROLLERHOST_H_

#include <gphost.h>

class ControllerHost : public GPHost {
public:
    virtual void initialize(uint8_t dev_addr, uint8_t instance, uint16_t vendor_id, uint16_t product_id, uint8_t const* desc_report, uint16_t desc_len) final;
    virtual void gamepad(Gamepad * gamepad);
    virtual void update() {}
    virtual void shutdown() {}
    virtual void set_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len) {}
    virtual void get_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len) {}
protected:
    struct Rumble {
        uint8_t left = 0;       // strong, low frequency motor
        uint8_t right = 0;      // weak, high frequency motor
        bool operator==(const Rumble & o) const { return left == o.left && right == o.right; }
        bool operator!=(const Rumble & o) const { return !(*this == o); }
    };

    virtual void start(uint8_t const* desc_report, uint16_t desc_len) {}

    void resetState();
    void setButton(uint32_t mask, bool pressed) { if ( pressed ) _controller_host_state.buttons |= mask; }
    void setDpad(bool up, bool down, bool left, bool right);

    // Also presses L2/R2 so analog triggers work in modes that only know buttons
    void setTriggers(uint8_t left, uint8_t right);

    // Signed stick values, -32768..32767 with up/right positive
    void setLeftStick(int16_t x, int16_t y);
    void setRightStick(int16_t x, int16_t y);

    // Rumble the console asks for, and the player number 1-4 (1 if unknown)
    static Rumble requestedRumble();
    static uint8_t playerNumber();

    bool _hasAnalogTriggers = true;
    bool _hasLeftStick = true;
    bool _hasRightStick = true;
};

#endif // _CONTROLLERHOST_H_
