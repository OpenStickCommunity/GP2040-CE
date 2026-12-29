/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "hosts/ControllerHost.h"

#include "storagemanager.h"

// How far an analog trigger has to move before it counts as L2/R2
static constexpr uint8_t TRIGGER_PRESS_THRESHOLD = 30;

static uint16_t stickToAxis(int16_t value) {
    return static_cast<uint16_t>(static_cast<int32_t>(value) + 32768);
}

static uint16_t stickToInvertedAxis(int16_t value) {
    return static_cast<uint16_t>(32767 - static_cast<int32_t>(value));
}

void ControllerHost::initialize(uint8_t dev_addr, uint8_t instance, uint16_t vendor_id, uint16_t product_id, uint8_t const* desc_report, uint16_t desc_len) {
    _dev_addr = dev_addr;
    _instance = instance;
    _vendor_id = vendor_id;
    _product_id = product_id;

    resetState();
    start(desc_report, desc_len);
}

void ControllerHost::resetState() {
    _controller_host_state = GamepadState();
}

void ControllerHost::gamepad(Gamepad * gamepad) {
    gamepad->state.dpad         |= _controller_host_state.dpad;
    gamepad->state.dpadOriginal |= _controller_host_state.dpad;
    gamepad->state.buttons      |= _controller_host_state.buttons;
    if ( _hasLeftStick ) {
        gamepad->hasLeftAnalogStick = true;
        gamepad->state.lx = _controller_host_state.lx;
        gamepad->state.ly = _controller_host_state.ly;
    }
    if ( _hasRightStick ) {
        gamepad->hasRightAnalogStick = true;
        gamepad->state.rx = _controller_host_state.rx;
        gamepad->state.ry = _controller_host_state.ry;
    }
    if ( _hasAnalogTriggers ) {
        gamepad->hasAnalogTriggers = true;
        gamepad->state.lt = _controller_host_state.lt;
        gamepad->state.rt = _controller_host_state.rt;
    }
}

void ControllerHost::setDpad(bool up, bool down, bool left, bool right) {
    _controller_host_state.dpad =
        (up ? GAMEPAD_MASK_UP : 0) | (down ? GAMEPAD_MASK_DOWN : 0) |
        (left ? GAMEPAD_MASK_LEFT : 0) | (right ? GAMEPAD_MASK_RIGHT : 0);
}

void ControllerHost::setTriggers(uint8_t left, uint8_t right) {
    _controller_host_state.lt = left;
    _controller_host_state.rt = right;
    setButton(GAMEPAD_MASK_L2, left >= TRIGGER_PRESS_THRESHOLD);
    setButton(GAMEPAD_MASK_R2, right >= TRIGGER_PRESS_THRESHOLD);
}

void ControllerHost::setLeftStick(int16_t x, int16_t y) {
    _controller_host_state.lx = stickToAxis(x);
    _controller_host_state.ly = stickToInvertedAxis(y);
}

void ControllerHost::setRightStick(int16_t x, int16_t y) {
    _controller_host_state.rx = stickToAxis(x);
    _controller_host_state.ry = stickToInvertedAxis(y);
}

ControllerHost::Rumble ControllerHost::requestedRumble() {
    auto & haptics = Storage::getInstance().GetProcessedGamepad()->auxState.haptics;
    haptics.leftActuator.enabled = true;
    haptics.rightActuator.enabled = true;

    Rumble rumble;
    if ( haptics.leftActuator.active ) rumble.left = haptics.leftActuator.intensity;
    if ( haptics.rightActuator.active ) rumble.right = haptics.rightActuator.intensity;
    return rumble;
}

uint8_t ControllerHost::playerNumber() {
    const uint32_t player = Storage::getInstance().GetProcessedGamepad()->auxState.playerID.value;
    return (player >= 1 && player <= 4) ? player : 1;
}
