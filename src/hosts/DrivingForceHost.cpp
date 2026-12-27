/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "hosts/DrivingForceHost.h"

#include "tusb.h"
#include "class/hid/hid_host.h"
#include "drivers/ps3/PS3Descriptors.h"

void DrivingForceHost::start(uint8_t const* desc_report, uint16_t desc_len) {
    _hasRightStick = false;

    static constexpr uint8_t command[] = { 0xF8, 0x09, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00 };
    tuh_hid_send_report(_dev_addr, _instance, 0, command, sizeof(command));
}

void DrivingForceHost::process(uint8_t const* report, uint16_t len) {
    if ( len < sizeof(PS3WheelReport) ) return;

    PS3WheelReport in;
    memcpy(&in, report, sizeof(in));

    static constexpr uint8_t HAT_TO_DPAD[] = {
        GAMEPAD_MASK_UP, GAMEPAD_MASK_UP | GAMEPAD_MASK_RIGHT,
        GAMEPAD_MASK_RIGHT, GAMEPAD_MASK_RIGHT | GAMEPAD_MASK_DOWN,
        GAMEPAD_MASK_DOWN, GAMEPAD_MASK_DOWN | GAMEPAD_MASK_LEFT,
        GAMEPAD_MASK_LEFT, GAMEPAD_MASK_LEFT | GAMEPAD_MASK_UP,
    };
    _controller_host_state.dpad = in.dpadDirection < sizeof(HAT_TO_DPAD) ? HAT_TO_DPAD[in.dpadDirection] : 0;

    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_B1, in.buttonSouth);
    setButton(GAMEPAD_MASK_B2, in.buttonEast);
    setButton(GAMEPAD_MASK_B3, in.buttonWest);
    setButton(GAMEPAD_MASK_B4, in.buttonNorth);
    setButton(GAMEPAD_MASK_L1, in.buttonL1);
    setButton(GAMEPAD_MASK_R1, in.buttonR1);
    setButton(GAMEPAD_MASK_S1, in.buttonSelect);
    setButton(GAMEPAD_MASK_S2, in.buttonStart);
    setButton(GAMEPAD_MASK_L3, in.buttonL3);
    setButton(GAMEPAD_MASK_R3, in.buttonR3);

    // Pedals read 0xFF when released
    setTriggers(0xFF - in.brakePedal, 0xFF - in.gasPedal);
    setButton(GAMEPAD_MASK_L2, in.buttonL2);
    setButton(GAMEPAD_MASK_R2, in.buttonR2);

    const uint32_t steering = in.steeringLow | (in.steeringHigh << 8);
    _controller_host_state.lx = steering * GAMEPAD_JOYSTICK_MAX / PS3_WHEEL_MAX;
}
