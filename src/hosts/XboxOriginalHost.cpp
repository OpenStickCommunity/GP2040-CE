/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "hosts/XboxOriginalHost.h"

#include "tusb.h"
#include "drivers/shared/xinput_host.h"
#include "drivers/xboxog/xid/xid_gamepad.h"

// The face buttons are pressure sensitive
static constexpr uint8_t PRESSURE_THRESHOLD = 0x20;

void XboxOriginalHost::start(uint8_t const* desc_report, uint16_t desc_len) {
    tuh_xinput_receive_report(_dev_addr, _instance);
}

void XboxOriginalHost::update() {
    const Rumble rumble = requestedRumble();
    if ( rumble == _shownRumble ) return;
    const uint8_t out[] = { 0x00, 0x06, 0x00, rumble.left, 0x00, rumble.right };
    if ( tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out)) ) _shownRumble = rumble;
}

void XboxOriginalHost::process(uint8_t const* report, uint16_t len) {
    if ( len < sizeof(USB_XboxGamepad_InReport_t) || report[0] != 0x00 ) return;

    USB_XboxGamepad_InReport_t in;
    memcpy(&in, report, sizeof(in));

    setDpad(in.dButtons & 0x01, in.dButtons & 0x02, in.dButtons & 0x04, in.dButtons & 0x08);
    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_S2, in.dButtons & 0x10);
    setButton(GAMEPAD_MASK_S1, in.dButtons & 0x20);
    setButton(GAMEPAD_MASK_L3, in.dButtons & 0x40);
    setButton(GAMEPAD_MASK_R3, in.dButtons & 0x80);
    setButton(GAMEPAD_MASK_B1, in.A > PRESSURE_THRESHOLD);
    setButton(GAMEPAD_MASK_B2, in.B > PRESSURE_THRESHOLD);
    setButton(GAMEPAD_MASK_B3, in.X > PRESSURE_THRESHOLD);
    setButton(GAMEPAD_MASK_B4, in.Y > PRESSURE_THRESHOLD);
    // Black and white sit where later controllers have their bumpers
    setButton(GAMEPAD_MASK_R1, in.BLACK > PRESSURE_THRESHOLD);
    setButton(GAMEPAD_MASK_L1, in.WHITE > PRESSURE_THRESHOLD);

    setTriggers(in.L, in.R);
    setLeftStick(in.leftStickX, in.leftStickY);
    setRightStick(in.rightStickX, in.rightStickY);
}
