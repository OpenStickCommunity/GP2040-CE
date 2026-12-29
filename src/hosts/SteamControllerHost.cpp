/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/SteamControllerHost.h"

#include "tusb.h"
#include "class/hid/hid_host.h"

namespace {

constexpr uint8_t COMMAND_CLEAR_MAPPINGS = 0x81;
constexpr uint8_t COMMAND_SET_SETTINGS = 0x87;

constexpr uint8_t SETTING_LEFT_TRACKPAD_MODE = 7;
constexpr uint8_t SETTING_RIGHT_TRACKPAD_MODE = 8;
constexpr uint8_t SETTING_LIZARD_MODE = 9;
constexpr uint8_t TRACKPAD_MODE_NONE = 7;

// Another slot of a receiver takes over after this much silence
constexpr uint32_t SLOT_TIMEOUT_MS = 1000;

int16_t readS16(uint8_t const* data) { return static_cast<int16_t>(data[0] | (data[1] << 8)); }

} // namespace

void SteamHostBase::process_instance(uint8_t instance, uint8_t const* report, uint16_t len) {
    const uint32_t now = getMillis();
    const bool isCurrent = instance == _instance;
    if ( !isCurrent && _lastInput != 0 && now - _lastInput < SLOT_TIMEOUT_MS ) return;
    if ( !decode(report, len) ) return;

    _lastInput = now;
    if ( !isCurrent ) {
        _instance = instance;
        _configured = false;
        _lastConfigure = 0;
    }
}

void SteamHostBase::update() {
    const uint32_t now = getMillis();

    // The receiver stays plugged in when the controller turns off
    if ( _lastInput != 0 && now - _lastInput > SLOT_TIMEOUT_MS ) {
        resetState();
        _lastInput = 0;
    }

    if ( now - _lastConfigure < (_configured ? MAINTENANCE_INTERVAL_MS : CONFIGURE_INTERVAL_MS) ) return;
    _configured = configure();
    _lastConfigure = now;
}

bool SteamHostBase::sendFeature(uint8_t reportId) {
    return tuh_hid_set_report(_dev_addr, _instance, reportId, HID_REPORT_TYPE_FEATURE, _feature, FEATURE_SIZE);
}

bool SteamControllerHost::configure() {
    memset(_feature, 0, sizeof(_feature));
    if ( !_mappingsCleared ) {
        _feature[0] = COMMAND_CLEAR_MAPPINGS;
        _mappingsCleared = sendFeature(0);
        return false;
    }

    _feature[0] = COMMAND_SET_SETTINGS;
    _feature[1] = 6;
    _feature[2] = SETTING_LEFT_TRACKPAD_MODE;
    _feature[3] = TRACKPAD_MODE_NONE;
    _feature[5] = SETTING_RIGHT_TRACKPAD_MODE;
    _feature[6] = TRACKPAD_MODE_NONE;
    if ( !sendFeature(0) ) return false;
    _mappingsCleared = false;
    return true;
}

bool SteamControllerHost::decode(uint8_t const* report, uint16_t len) {
    // Version 1, type 1: controller state
    if ( len < 24 || report[0] != 0x01 || report[1] != 0x00 || report[2] != 0x01 ) return false;

    const uint8_t b0 = report[8];
    const uint8_t b1 = report[9];
    const uint8_t b2 = report[10];

    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_R1, b0 & 0x04);
    setButton(GAMEPAD_MASK_L1, b0 & 0x08);
    setButton(GAMEPAD_MASK_B4, b0 & 0x10);
    setButton(GAMEPAD_MASK_B2, b0 & 0x20);
    setButton(GAMEPAD_MASK_B3, b0 & 0x40);
    setButton(GAMEPAD_MASK_B1, b0 & 0x80);

    // The d-pad is the left trackpad, pressed near an edge
    setDpad(b1 & 0x01, b1 & 0x08, b1 & 0x04, b1 & 0x02);
    setButton(GAMEPAD_MASK_S1, b1 & 0x10);
    setButton(GAMEPAD_MASK_A1, b1 & 0x20);
    setButton(GAMEPAD_MASK_S2, b1 & 0x40);
    setButton(GAMEPAD_MASK_E2, b1 & 0x80);      // left grip

    setButton(GAMEPAD_MASK_E1, b2 & 0x01);      // right grip
    setButton(GAMEPAD_MASK_R3, b2 & 0x04);      // right trackpad click
    setButton(GAMEPAD_MASK_L3, b2 & 0x40);

    setTriggers(report[12], report[11]);
    setButton(GAMEPAD_MASK_R2, b0 & 0x01);
    setButton(GAMEPAD_MASK_L2, b0 & 0x02);

    // The stick and the left trackpad share these fields. While both are in
    // use they take turns, so the last stick position is kept.
    const bool leftPadTouched = b2 & 0x08;
    const bool leftPadAndStick = b2 & 0x80;
    if ( !leftPadTouched ) {
        setLeftStick(readS16(&report[16]), readS16(&report[18]));
    } else if ( !leftPadAndStick ) {
        setLeftStick(0, 0);
    }
    setRightStick(readS16(&report[20]), readS16(&report[22]));
    return true;
}

static constexpr uint8_t STEAM2_REPORT_FEATURE = 0x01;
static constexpr uint8_t STEAM2_REPORT_RUMBLE = 0x80;
static constexpr uint32_t STEAM2_RUMBLE_RESEND_MS = 40;

bool SteamController2Host::configure() {
    memset(_feature, 0, sizeof(_feature));
    _feature[0] = STEAM2_REPORT_FEATURE;
    _feature[1] = COMMAND_SET_SETTINGS;
    _feature[2] = 3;
    _feature[3] = SETTING_LIZARD_MODE;
    return sendFeature(STEAM2_REPORT_FEATURE);
}

void SteamController2Host::update() {
    SteamHostBase::update();

    // Rumble stops by itself unless it is refreshed
    const Rumble rumble = requestedRumble();
    const uint32_t now = getMillis();
    const bool active = rumble.left > 0 || rumble.right > 0;
    if ( rumble == _shownRumble && !(active && now - _lastRumble >= STEAM2_RUMBLE_RESEND_MS) ) return;
    const uint8_t out[] = {
        STEAM2_REPORT_RUMBLE, 0x00, 0x00, 0x00,
        rumble.left, rumble.left, 0x00,         // 16-bit strength, gain
        rumble.right, rumble.right, 0x00,
    };
    if ( tuh_hid_send_report(_dev_addr, _instance, 0, out, sizeof(out)) ) {
        _shownRumble = rumble;
        _lastRumble = now;
    }
}

bool SteamController2Host::decode(uint8_t const* report, uint16_t len) {
    if ( len < 18 || (report[0] != 0x42 && report[0] != 0x45 && report[0] != 0x47) ) return false;

    struct ButtonMap { uint32_t source; uint32_t target; };
    static constexpr ButtonMap BUTTON_MAP[] = {
        { 0x00000001, GAMEPAD_MASK_B1 }, { 0x00000002, GAMEPAD_MASK_B2 },
        { 0x00000004, GAMEPAD_MASK_B3 }, { 0x00000008, GAMEPAD_MASK_B4 },
        { 0x00000010, GAMEPAD_MASK_A2 },                                    // quick access
        { 0x00000020, GAMEPAD_MASK_R3 }, { 0x00008000, GAMEPAD_MASK_L3 },
        { 0x00000040, GAMEPAD_MASK_S2 }, { 0x00004000, GAMEPAD_MASK_S1 },
        { 0x00000200, GAMEPAD_MASK_R1 }, { 0x00080000, GAMEPAD_MASK_L1 },
        { 0x00010000, GAMEPAD_MASK_A1 },
        { 0x00000080, GAMEPAD_MASK_E1 }, { 0x00020000, GAMEPAD_MASK_E2 },   // R4, L4
        { 0x00000100, GAMEPAD_MASK_E3 }, { 0x00040000, GAMEPAD_MASK_E4 },   // R5, L5
        { 0x00800000, GAMEPAD_MASK_R2 }, { 0x08000000, GAMEPAD_MASK_L2 },   // trigger clicks
    };

    uint32_t buttons;
    memcpy(&buttons, &report[2], sizeof(buttons));
    _controller_host_state.buttons = 0;
    for (const ButtonMap & entry : BUTTON_MAP) setButton(entry.target, buttons & entry.source);
    setDpad(buttons & 0x2000, buttons & 0x0400, buttons & 0x1000, buttons & 0x0800);

    const int16_t left = readS16(&report[6]);
    const int16_t right = readS16(&report[8]);
    setTriggers(left > 0 ? left >> 7 : 0, right > 0 ? right >> 7 : 0);
    setLeftStick(readS16(&report[10]), readS16(&report[12]));
    setRightStick(readS16(&report[14]), readS16(&report[16]));
    return true;
}
