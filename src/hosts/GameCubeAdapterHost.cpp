/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/GameCubeAdapterHost.h"

#include <algorithm>

#include "tusb.h"
#include "class/hid/hid_host.h"

static constexpr uint8_t REPORT_INPUT = 0x21;
static constexpr uint8_t COMMAND_RUMBLE = 0x11;
static constexpr uint8_t COMMAND_START = 0x13;
static constexpr uint8_t PORT_DATA_SIZE = 9;
static constexpr uint32_t START_RETRY_MS = 250;

// GameCube sticks only reach about 100 steps from the center
static int16_t scaleStick(uint8_t value) {
    const int32_t scaled = (static_cast<int32_t>(value) - 128) * 330;
    return static_cast<int16_t>(std::clamp<int32_t>(scaled, -32768, 32767));
}

// The analog triggers never go down to 0 or up to 255
static uint8_t scaleTrigger(uint8_t value) {
    constexpr int32_t released = 40;
    constexpr int32_t pressed = 210;
    return static_cast<uint8_t>(std::clamp<int32_t>((value - released) * 255 / (pressed - released), 0, 255));
}

void GameCubeAdapterHost::update() {
    const uint32_t now = getMillis();
    if ( !_receiving ) {
        if ( _lastStart == 0 || now - _lastStart > START_RETRY_MS ) {
            tuh_hid_send_report(_dev_addr, _instance, 0, &COMMAND_START, 1);
            _lastStart = now;
        }
        return;
    }

    if ( _port == NO_PORT ) return;
    const Rumble rumble = requestedRumble();
    const bool rumbling = rumble.left > 0 || rumble.right > 0;
    if ( rumbling == _rumbling ) return;
    uint8_t out[1 + PORT_COUNT] = { COMMAND_RUMBLE };
    out[1 + _port] = rumbling ? 1 : 0;
    if ( tuh_hid_send_report(_dev_addr, _instance, 0, out, sizeof(out)) ) _rumbling = rumbling;
}

void GameCubeAdapterHost::process(uint8_t const* report, uint16_t len) {
    if ( len < 1 + PORT_COUNT * PORT_DATA_SIZE || report[0] != REPORT_INPUT ) return;
    _receiving = true;

    auto portData = [report](uint8_t port) { return report + 1 + port * PORT_DATA_SIZE; };
    auto connected = [&](uint8_t port) { return (portData(port)[0] & 0x30) != 0; };

    if ( _port != NO_PORT && !connected(_port) ) {
        _port = NO_PORT;
        _rumbling = false;
        resetState();
    }
    for (uint8_t port = 0; port < PORT_COUNT && _port == NO_PORT; port++) {
        if ( connected(port) ) _port = port;
    }
    if ( _port == NO_PORT ) return;

    uint8_t const* data = portData(_port);
    setDpad(data[1] & 0x80, data[1] & 0x40, data[1] & 0x10, data[1] & 0x20);
    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_B1, data[1] & 0x01);     // A
    setButton(GAMEPAD_MASK_B3, data[1] & 0x02);     // B
    setButton(GAMEPAD_MASK_B2, data[1] & 0x04);     // X
    setButton(GAMEPAD_MASK_B4, data[1] & 0x08);     // Y
    setButton(GAMEPAD_MASK_S2, data[2] & 0x01);     // Start
    setButton(GAMEPAD_MASK_R1, data[2] & 0x02);     // Z

    setLeftStick(scaleStick(data[3]), scaleStick(data[4]));
    setRightStick(scaleStick(data[5]), scaleStick(data[6]));
    setTriggers(scaleTrigger(data[7]), scaleTrigger(data[8]));
    setButton(GAMEPAD_MASK_L2, data[2] & 0x08);     // click at the end of the travel
    setButton(GAMEPAD_MASK_R2, data[2] & 0x04);
}
