/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// Reads a HID report descriptor and finds the buttons, axes and hats of the
// first gamepad or joystick in it. Has no USB dependencies.
//
// Controls are numbered the way SDL numbers them: buttons and axes are each
// sorted by HID usage. That keeps SDL mapping strings valid here.

#ifndef _HIDREPORTLAYOUT_H_
#define _HIDREPORTLAYOUT_H_

#include <cstddef>
#include <cstdint>

// Short summary, cheap enough to run on any HID interface that is plugged in
struct HIDDescriptorInfo {
    bool isGamepad = false;             // Has a gamepad, joystick or multi-axis collection
    bool isVendorDefined = false;       // Has a vendor-specific collection
    bool gamepadHasReport1 = false;     // The gamepad sends input report 0x01
};

class HIDReportLayout {
public:
    static constexpr uint8_t MAX_BUTTONS = 64;
    static constexpr uint8_t MAX_AXES = 12;
    static constexpr uint8_t MAX_HATS = 4;

    enum AxisUsage : uint16_t {
        AXIS_X = 0x30, AXIS_Y = 0x31, AXIS_Z = 0x32,
        AXIS_RX = 0x33, AXIS_RY = 0x34, AXIS_RZ = 0x35,
        AXIS_SLIDER = 0x36, AXIS_DIAL = 0x37, AXIS_WHEEL = 0x38,
        // Simulation page. The values do not overlap with the ones above.
        AXIS_RUDDER = 0xBA, AXIS_THROTTLE = 0xBB, AXIS_ACCELERATOR = 0xC4, AXIS_BRAKE = 0xC5,
    };

    static constexpr uint8_t HAT_UP = 1, HAT_RIGHT = 2, HAT_DOWN = 4, HAT_LEFT = 8;

    static HIDDescriptorInfo inspect(const uint8_t * descriptor, uint16_t length);

    // Returns false when there is no gamepad with at least one control
    bool parse(const uint8_t * descriptor, uint16_t length);

    // Updates the control values. Returns false for a report that carries none.
    bool read(const uint8_t * report, uint16_t length);

    uint8_t buttonCount() const { return _buttonCount; }
    uint8_t axisCount() const { return _axisCount; }
    uint8_t hatCount() const { return _hatCount; }

    bool button(uint8_t index) const { return index < _buttonCount && ((_buttonValues >> index) & 1); }
    uint16_t axis(uint8_t index) const { return index < _axisCount ? _axes[index].value : 0x7FFF; }
    uint8_t hat(uint8_t index) const { return index < _hatCount ? _hats[index].value : 0; }

    int8_t findAxis(uint16_t usage) const;

private:
    struct Button {
        uint16_t usage;
        uint16_t bitOffset;
        uint8_t reportId;
        uint8_t bitSize;
    };
    struct Field {
        uint16_t usage;
        uint16_t bitOffset;
        uint8_t reportId;
        uint8_t bitSize;
        int32_t minimum;
        int32_t maximum;
        uint16_t value;     // axes: 0..0xFFFF, hats: direction mask
    };

    void addControl(uint16_t usagePage, uint16_t usage, uint8_t reportId, uint32_t bitOffset, uint8_t bitSize, int32_t minimum, int32_t maximum);

    Button _buttons[MAX_BUTTONS];
    Field _axes[MAX_AXES];
    Field _hats[MAX_HATS];
    uint64_t _buttonValues = 0;
    uint8_t _buttonCount = 0;
    uint8_t _axisCount = 0;
    uint8_t _hatCount = 0;
    bool _usesReportIds = false;
};

#endif // _HIDREPORTLAYOUT_H_
