/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/DualShock3Host.h"

#include "tusb.h"
#include "class/hid/hid_host.h"
#include "drivers/ps3/PS3Descriptors.h"

static constexpr uint32_t REQUEST_INTERVAL_MS = 20;
static constexpr uint8_t OUTPUT_REPORT_ID = 0x01;

// Bytes of the input report that are really sent up to the analog triggers
static constexpr uint16_t MIN_INPUT_LENGTH = 20;

void DualShock3Host::update() {
    const uint32_t now = getMillis();
    if ( now - _lastRequest < REQUEST_INTERVAL_MS ) return;

    // Some copies stall one of these requests. Every step therefore continues
    // after a fixed time instead of waiting for an answer.
    switch ( _step ) {
        case Step::ReadPairing:
            if ( tuh_hid_get_report(_dev_addr, _instance, PS3_GET_PAIRING_INFO, HID_REPORT_TYPE_FEATURE, _transfer, 17) ) _step = Step::ReadState;
            break;
        case Step::ReadState:
            if ( tuh_hid_get_report(_dev_addr, _instance, PS3_FEATURE_F5, HID_REPORT_TYPE_FEATURE, _transfer, 8) ) _step = Step::Ready;
            break;
        case Step::Ready: {
            const uint8_t player = playerNumber();
            const Rumble rumble = requestedRumble();
            if ( player == _shownPlayer && rumble == _shownRumble ) return;
            fillOutput(player, rumble);
            if ( tuh_hid_set_report(_dev_addr, _instance, OUTPUT_REPORT_ID, HID_REPORT_TYPE_OUTPUT, _transfer, OUTPUT_SIZE) ) {
                _shownPlayer = player;
                _shownRumble = rumble;
            }
            break;
        }
    }
    _lastRequest = now;
}

void DualShock3Host::fillOutput(uint8_t player, const Rumble & rumble) {
    memset(_transfer, 0, sizeof(_transfer));
    _transfer[1] = 0xFF;                        // right motor: duration, on/off
    _transfer[2] = rumble.right > 0 ? 1 : 0;
    _transfer[3] = 0xFF;                        // left motor: duration, strength
    _transfer[4] = rumble.left;
    _transfer[9] = 1 << player;                 // LEDs start at bit 1
    static constexpr uint8_t ledTiming[] = { 0xFF, 0x27, 0x10, 0x00, 0x32 };
    for (uint8_t led = 0; led < 4; led++) {
        memcpy(&_transfer[10 + led * sizeof(ledTiming)], ledTiming, sizeof(ledTiming));
    }
}

void DualShock3Host::process(uint8_t const* report, uint16_t len) {
    // Byte 1 is 0xFF in the empty reports sent before the controller is ready
    if ( len < MIN_INPUT_LENGTH || report[0] != 0x01 || report[1] == 0xFF ) return;

    PS3Report in;
    memset(&in, 0, sizeof(in));
    memcpy(&in, report, len < sizeof(in) ? len : sizeof(in));

    setDpad(in.dpadUp, in.dpadDown, in.dpadLeft, in.dpadRight);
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
    setButton(GAMEPAD_MASK_A1, in.buttonPS);

    setTriggers(in.buttonL2Analog, in.buttonR2Analog);
    setButton(GAMEPAD_MASK_L2, in.buttonL2);
    setButton(GAMEPAD_MASK_R2, in.buttonR2);

    _controller_host_state.lx = in.leftStickX * 0x101;
    _controller_host_state.ly = in.leftStickY * 0x101;
    _controller_host_state.rx = in.rightStickX * 0x101;
    _controller_host_state.ry = in.rightStickY * 0x101;
}
