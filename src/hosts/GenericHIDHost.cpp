/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "hosts/GenericHIDHost.h"

#include <algorithm>

namespace {

// Button order of PS3, Switch and most third-party HID pads and arcade sticks
constexpr HidMapping PLAYSTATION_BUTTONS =
    "x:b0,a:b1,b:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
    "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
    "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8";

// Button order of Android and Bluetooth-style pads
constexpr HidMapping ANDROID_BUTTONS =
    "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
    "back:b10,start:b11,guide:b12,leftstick:b13,rightstick:b14,"
    "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8";

constexpr uint32_t OUTPUT_BUTTONS[] = {
    0, 0, 0, 0,     // d-pad
    GAMEPAD_MASK_B1, GAMEPAD_MASK_B2, GAMEPAD_MASK_B3, GAMEPAD_MASK_B4,
    GAMEPAD_MASK_L1, GAMEPAD_MASK_R1, GAMEPAD_MASK_L2, GAMEPAD_MASK_R2,
    GAMEPAD_MASK_S1, GAMEPAD_MASK_S2, GAMEPAD_MASK_L3, GAMEPAD_MASK_R3,
    GAMEPAD_MASK_A1, GAMEPAD_MASK_A2, GAMEPAD_MASK_A3, GAMEPAD_MASK_A4,
    GAMEPAD_MASK_E1, GAMEPAD_MASK_E2, GAMEPAD_MASK_E3, GAMEPAD_MASK_E4,
};
static_assert(sizeof(OUTPUT_BUTTONS) / sizeof(OUTPUT_BUTTONS[0]) == static_cast<size_t>(HidOutput::LeftX));

constexpr uint8_t OUTPUT_DPAD[] = { GAMEPAD_MASK_UP, GAMEPAD_MASK_DOWN, GAMEPAD_MASK_LEFT, GAMEPAD_MASK_RIGHT };

} // namespace

void GenericHIDHost::start(uint8_t const* desc_report, uint16_t desc_len) {
    _layout.parse(desc_report, desc_len);

    _bindingCount = HostRegistry::loadBindings(_match, _bindings);
    if ( _bindingCount == 0 ) {
        chooseAutomaticMapping();
    } else if ( _match.windowsAxes &&
        (_layout.findAxis(HIDReportLayout::AXIS_ACCELERATOR) >= 0 || _layout.findAxis(HIDReportLayout::AXIS_BRAKE) >= 0) ) {
        replaceAxisBindings();
    }

    // Leave analog controls the device does not have to the GP2040-CE board
    _hasLeftStick = _hasRightStick = _hasAnalogTriggers = false;
    auto noteAnalog = [this](const HidBinding & binding) {
        switch ( binding.output ) {
            case HidOutput::LeftX: case HidOutput::LeftY: _hasLeftStick = true; break;
            case HidOutput::RightX: case HidOutput::RightY: _hasRightStick = true; break;
            case HidOutput::L2: case HidOutput::R2:
                if ( binding.input() == HidInput::Axis ) _hasAnalogTriggers = true;
                break;
            default: break;
        }
    };
    for (uint8_t i = 0; i < _bindingCount; i++) {
        if ( _axisOverrideCount == 0 || !isStickOrTrigger(_bindings[i].output) ) noteAnalog(_bindings[i]);
    }
    for (uint8_t i = 0; i < _axisOverrideCount; i++) noteAnalog(_axisOverrides[i]);
}

void GenericHIDHost::chooseAutomaticMapping() {
    const bool pedals = _layout.findAxis(HIDReportLayout::AXIS_ACCELERATOR) >= 0;
    const HidMapping & buttons = pedals ? ANDROID_BUTTONS : PLAYSTATION_BUTTONS;
    std::copy(buttons.bindings, buttons.bindings + buttons.count, _bindings);
    _bindingCount = buttons.count;
    replaceAxisBindings();
}

void GenericHIDHost::replaceAxisBindings() {
    const int8_t z = _layout.findAxis(HIDReportLayout::AXIS_Z);
    const int8_t rx = _layout.findAxis(HIDReportLayout::AXIS_RX);
    const int8_t ry = _layout.findAxis(HIDReportLayout::AXIS_RY);
    const int8_t rz = _layout.findAxis(HIDReportLayout::AXIS_RZ);
    int8_t leftTrigger = _layout.findAxis(HIDReportLayout::AXIS_BRAKE);
    int8_t rightTrigger = _layout.findAxis(HIDReportLayout::AXIS_ACCELERATOR);

    addAxisOverride(HidOutput::LeftX, _layout.findAxis(HIDReportLayout::AXIS_X));
    addAxisOverride(HidOutput::LeftY, _layout.findAxis(HIDReportLayout::AXIS_Y));
    if ( z >= 0 && rz >= 0 ) {
        addAxisOverride(HidOutput::RightX, z);
        addAxisOverride(HidOutput::RightY, rz);
        if ( leftTrigger < 0 && rightTrigger < 0 && rx >= 0 && ry >= 0 ) {
            leftTrigger = rx;
            rightTrigger = ry;
        }
    } else if ( rx >= 0 && ry >= 0 ) {
        addAxisOverride(HidOutput::RightX, rx);
        addAxisOverride(HidOutput::RightY, ry);
    }
    addAxisOverride(HidOutput::L2, leftTrigger);
    addAxisOverride(HidOutput::R2, rightTrigger);
}

void GenericHIDHost::addAxisOverride(HidOutput output, int8_t axis) {
    if ( axis < 0 || _axisOverrideCount == MAX_AXIS_OVERRIDES ) return;
    HidBinding & binding = _axisOverrides[_axisOverrideCount++];
    binding.output = output;
    binding.flags = static_cast<uint8_t>(HidInput::Axis);
    binding.index = axis;
}

void GenericHIDHost::process(uint8_t const* report, uint16_t len) {
    if ( !_layout.read(report, len) ) return;

    resetState();
    for (uint8_t i = 0; i < _bindingCount; i++) {
        const HidBinding & binding = _bindings[i];
        // Trigger buttons stay, only the axes are replaced
        if ( _axisOverrideCount > 0 && binding.input() == HidInput::Axis && isStickOrTrigger(binding.output) ) continue;
        apply(binding);
    }
    for (uint8_t i = 0; i < _axisOverrideCount; i++) apply(_axisOverrides[i]);
}

void GenericHIDHost::apply(const HidBinding & binding) {
    // Half axes are stretched over the whole range
    uint32_t value = 0;
    switch ( binding.input() ) {
        case HidInput::Button:
            if ( _layout.button(binding.index) ) value = 0xFFFF;
            break;
        case HidInput::Hat:
            if ( _layout.hat(binding.index >> 4) & binding.index & 0x0F ) value = 0xFFFF;
            break;
        case HidInput::Axis:
            if ( binding.index >= _layout.axisCount() ) return;
            value = _layout.axis(binding.index);
            if ( binding.flags & HidBinding::INPUT_INV ) value = 0xFFFF - value;
            if ( binding.flags & HidBinding::INPUT_POS ) {
                value = value > 0x8000 ? (value - 0x8000) * 0xFFFF / 0x7FFF : 0;
            } else if ( binding.flags & HidBinding::INPUT_NEG ) {
                value = value < 0x7FFF ? (0x7FFF - value) * 0xFFFF / 0x7FFF : 0;
            }
            break;
    }

    if ( binding.output >= HidOutput::LeftX ) {
        uint16_t & axis = binding.output == HidOutput::LeftX ? _controller_host_state.lx :
            binding.output == HidOutput::LeftY ? _controller_host_state.ly :
            binding.output == HidOutput::RightX ? _controller_host_state.rx : _controller_host_state.ry;
        if ( binding.flags & HidBinding::OUTPUT_POS ) {
            if ( value > 0 ) axis = GAMEPAD_JOYSTICK_MID + value * (GAMEPAD_JOYSTICK_MAX - GAMEPAD_JOYSTICK_MID) / 0xFFFF;
        } else if ( binding.flags & HidBinding::OUTPUT_NEG ) {
            if ( value > 0 ) axis = GAMEPAD_JOYSTICK_MID - value * GAMEPAD_JOYSTICK_MID / 0xFFFF;
        } else {
            axis = value;
        }
        return;
    }

    const bool pressed = value > 0x7FFF;
    switch ( binding.output ) {
        case HidOutput::DpadUp: case HidOutput::DpadDown: case HidOutput::DpadLeft: case HidOutput::DpadRight:
            if ( pressed ) _controller_host_state.dpad |= OUTPUT_DPAD[static_cast<uint8_t>(binding.output)];
            break;
        case HidOutput::L2:
            // The click of a trigger that also reports its position
            if ( _hasAnalogTriggers && binding.input() != HidInput::Axis ) {
                setButton(GAMEPAD_MASK_L2, pressed);
                break;
            }
            setTriggers(std::max<uint8_t>(_controller_host_state.lt, value >> 8), _controller_host_state.rt);
            break;
        case HidOutput::R2:
            if ( _hasAnalogTriggers && binding.input() != HidInput::Axis ) {
                setButton(GAMEPAD_MASK_R2, pressed);
                break;
            }
            setTriggers(_controller_host_state.lt, std::max<uint8_t>(_controller_host_state.rt, value >> 8));
            break;
        default:
            setButton(OUTPUT_BUTTONS[static_cast<uint8_t>(binding.output)], pressed);
            break;
    }
}
