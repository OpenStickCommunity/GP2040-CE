/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/Xbox360Host.h"

#include "tusb.h"
#include "drivers/shared/xinput_host.h"

void Xbox360Host::start(uint8_t const* desc_report, uint16_t desc_len) {
    tuh_xinput_receive_report(_dev_addr, _instance);
}

void Xbox360Host::update() {
    // A send fails while the previous one is still on the wire. The change is
    // then picked up again on the next update.
    const uint8_t player = playerNumber();
    if ( player != _shownPlayer ) {
        if ( sendLed(player) ) _shownPlayer = player;
        return;
    }

    const Rumble rumble = requestedRumble();
    if ( rumble != _shownRumble && sendRumble(rumble) ) {
        _shownRumble = rumble;
    }
}

bool Xbox360Host::sendLed(uint8_t player) {
    uint8_t out[sizeof(XBOX360_WIRED_LED)];
    memcpy(out, XBOX360_WIRED_LED, sizeof(out));
    out[2] = 5 + player;    // 6-9: one of the four segments stays on
    return tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out));
}

bool Xbox360Host::sendRumble(const Rumble & rumble) {
    uint8_t out[sizeof(XBOX360_WIRED_RUMBLE)];
    memcpy(out, XBOX360_WIRED_RUMBLE, sizeof(out));
    out[3] = rumble.left;
    out[4] = rumble.right;
    return tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out));
}

void Xbox360Host::process(uint8_t const* report, uint16_t len) {
    // Other report IDs carry LED and rumble status
    if ( len < sizeof(XInputReport) || report[0] != 0x00 ) return;

    XInputReport controller_report;
    memcpy(&controller_report, report, sizeof(controller_report));
    decode(controller_report);
}

void Xbox360Host::decode(const XInputReport & report) {
    setDpad(report.buttons1 & XBOX_MASK_UP, report.buttons1 & XBOX_MASK_DOWN,
        report.buttons1 & XBOX_MASK_LEFT, report.buttons1 & XBOX_MASK_RIGHT);

    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_S2, report.buttons1 & XBOX_MASK_START);
    setButton(GAMEPAD_MASK_S1, report.buttons1 & XBOX_MASK_BACK);
    setButton(GAMEPAD_MASK_L3, report.buttons1 & XBOX_MASK_LS);
    setButton(GAMEPAD_MASK_R3, report.buttons1 & XBOX_MASK_RS);
    setButton(GAMEPAD_MASK_L1, report.buttons2 & XBOX_MASK_LB);
    setButton(GAMEPAD_MASK_R1, report.buttons2 & XBOX_MASK_RB);
    setButton(GAMEPAD_MASK_A1, report.buttons2 & XBOX_MASK_HOME);
    setButton(GAMEPAD_MASK_B1, report.buttons2 & XBOX_MASK_A);
    setButton(GAMEPAD_MASK_B2, report.buttons2 & XBOX_MASK_B);
    setButton(GAMEPAD_MASK_B3, report.buttons2 & XBOX_MASK_X);
    setButton(GAMEPAD_MASK_B4, report.buttons2 & XBOX_MASK_Y);

    setTriggers(report.lt, report.rt);
    setLeftStick(report.lx, report.ly);
    setRightStick(report.rx, report.ry);
}

static constexpr uint8_t WIRELESS_OUT_SIZE = 12;

// Offset of the wired-style report inside a wireless one
static constexpr uint8_t WIRELESS_INPUT_OFFSET = 4;

void Xbox360WirelessHost::start(uint8_t const* desc_report, uint16_t desc_len) {
    tuh_xinput_receive_report(_dev_addr, _instance);
}

void Xbox360WirelessHost::update() {
    if ( !_presenceRequested ) {
        // Reports a controller that was already on when the receiver was plugged in
        static constexpr uint8_t request[WIRELESS_OUT_SIZE] = { 0x08, 0x00, 0x0F, 0xC0 };
        _presenceRequested = tuh_xinput_send_report(_dev_addr, _instance, request, sizeof(request));
        return;
    }
    if ( _connected ) Xbox360Host::update();
}

void Xbox360WirelessHost::process(uint8_t const* report, uint16_t len) {
    if ( len < 2 ) return;

    if ( report[0] & 0x08 ) {
        setConnected(report[1] & 0x80);
        return;
    }
    if ( !(report[1] & 0x01) || len < WIRELESS_INPUT_OFFSET + 14 ) return;

    setConnected(true);
    XInputReport controller_report;
    memset(&controller_report, 0, sizeof(controller_report));
    memcpy(&controller_report, report + WIRELESS_INPUT_OFFSET, 14);
    decode(controller_report);
}

void Xbox360WirelessHost::setConnected(bool connected) {
    if ( connected == _connected ) return;
    _connected = connected;
    _shownPlayer = 0;
    _shownRumble = Rumble();
    resetState();
}

bool Xbox360WirelessHost::sendLed(uint8_t player) {
    const uint8_t out[WIRELESS_OUT_SIZE] = { 0x00, 0x00, 0x08, static_cast<uint8_t>(0x40 | (5 + player)) };
    return tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out));
}

bool Xbox360WirelessHost::sendRumble(const Rumble & rumble) {
    const uint8_t out[WIRELESS_OUT_SIZE] = { 0x00, 0x01, 0x0F, 0xC0, 0x00, rumble.left, rumble.right };
    return tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out));
}
