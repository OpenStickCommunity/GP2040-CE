/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/SInputHost.h"

#include "tusb.h"
#include "class/hid/hid_host.h"
#include "drivers/sinput/SInputDescriptors.h"

static constexpr uint8_t OUTPUT_SIZE = 48;
static constexpr uint8_t HAPTIC_TYPE_RUMBLE = 0x02;

void SInputHost::update() {
    const uint8_t player = playerNumber();
    if ( player != _shownPlayer ) {
        const uint8_t out[OUTPUT_SIZE] = { SINPUT_OUTPUT_REPORT_ID, SINPUT_OUTPUT_CMD_PLAYER_LED, player };
        if ( tuh_hid_send_report(_dev_addr, _instance, 0, out, sizeof(out)) ) _shownPlayer = player;
        return;
    }

    const Rumble rumble = requestedRumble();
    if ( rumble == _shownRumble ) return;
    const uint8_t out[OUTPUT_SIZE] = {
        SINPUT_OUTPUT_REPORT_ID, SINPUT_OUTPUT_CMD_HAPTIC, HAPTIC_TYPE_RUMBLE,
        rumble.left, 0, rumble.right, 0,    // the zeros switch active braking off
    };
    if ( tuh_hid_send_report(_dev_addr, _instance, 0, out, sizeof(out)) ) _shownRumble = rumble;
}

void SInputHost::process(uint8_t const* report, uint16_t len) {
    if ( len < offsetof(SInputReport, imu_timestamp_us) || report[0] != SINPUT_INPUT_REPORT_ID ) return;

    SInputReport in;
    memset(&in, 0, sizeof(in));
    memcpy(&in, report, len < sizeof(in) ? len : sizeof(in));

    struct ButtonMap { uint32_t source; uint32_t target; };
    static constexpr ButtonMap BUTTON_MAP[] = {
        { SINPUT_MASK_SOUTH, GAMEPAD_MASK_B1 },         { SINPUT_MASK_EAST, GAMEPAD_MASK_B2 },
        { SINPUT_MASK_WEST, GAMEPAD_MASK_B3 },          { SINPUT_MASK_NORTH, GAMEPAD_MASK_B4 },
        { SINPUT_MASK_L_BUMPER, GAMEPAD_MASK_L1 },      { SINPUT_MASK_R_BUMPER, GAMEPAD_MASK_R1 },
        { SINPUT_MASK_L_TRIGGER, GAMEPAD_MASK_L2 },     { SINPUT_MASK_R_TRIGGER, GAMEPAD_MASK_R2 },
        { SINPUT_MASK_STICK_LEFT, GAMEPAD_MASK_L3 },    { SINPUT_MASK_STICK_RIGHT, GAMEPAD_MASK_R3 },
        { SINPUT_MASK_MINUS, GAMEPAD_MASK_S1 },         { SINPUT_MASK_PLUS, GAMEPAD_MASK_S2 },
        { SINPUT_MASK_HOME, GAMEPAD_MASK_A1 },          { SINPUT_MASK_CAPTURE, GAMEPAD_MASK_A2 },
        { SINPUT_MASK_TOUCHPAD_1, GAMEPAD_MASK_A3 },    { SINPUT_MASK_TOUCHPAD_2, GAMEPAD_MASK_A4 },
        { SINPUT_MASK_R_PADDLE_1, GAMEPAD_MASK_E1 },    { SINPUT_MASK_L_PADDLE_1, GAMEPAD_MASK_E2 },
        { SINPUT_MASK_R_PADDLE_2, GAMEPAD_MASK_E3 },    { SINPUT_MASK_L_PADDLE_2, GAMEPAD_MASK_E4 },
    };

    setDpad(in.buttons & SINPUT_MASK_DPAD_UP, in.buttons & SINPUT_MASK_DPAD_DOWN,
        in.buttons & SINPUT_MASK_DPAD_LEFT, in.buttons & SINPUT_MASK_DPAD_RIGHT);
    _controller_host_state.buttons = 0;
    for (const ButtonMap & entry : BUTTON_MAP) setButton(entry.target, in.buttons & entry.source);

    // Triggers rest at the minimum. Down is positive, as in GamepadState.
    setTriggers(static_cast<uint16_t>(in.trigger_l + 0x8000) >> 8, static_cast<uint16_t>(in.trigger_r + 0x8000) >> 8);
    _controller_host_state.lx = in.left_x + 0x8000;
    _controller_host_state.ly = in.left_y + 0x8000;
    _controller_host_state.rx = in.right_x + 0x8000;
    _controller_host_state.ry = in.right_y + 0x8000;
}
