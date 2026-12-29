/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _GENERICHIDHOST_H_
#define _GENERICHIDHOST_H_

#include "hosts/ControllerHost.h"
#include "hosts/HIDReportLayout.h"
#include "hosts/HostRegistry.h"

// Any HID gamepad. Without a mapping, one is picked from the report descriptor.
class GenericHIDHost : public ControllerHost {
public:
    explicit GenericHIDHost(const HostMatch & match) : _match(match) {}
    virtual void process(uint8_t const* report, uint16_t len);
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
private:
    static constexpr uint8_t MAX_AXIS_OVERRIDES = 6;

    void chooseAutomaticMapping();
    void replaceAxisBindings();
    void addAxisOverride(HidOutput output, int8_t axis);
    void apply(const HidBinding & binding);
    bool isStickOrTrigger(HidOutput output) const { return output >= HidOutput::LeftX || output == HidOutput::L2 || output == HidOutput::R2; }

    HostMatch _match;
    HidBinding _bindings[HidMapping::MAX_BINDINGS];
    uint8_t _bindingCount = 0;
    HIDReportLayout _layout;

    HidBinding _axisOverrides[MAX_AXIS_OVERRIDES];
    uint8_t _axisOverrideCount = 0;
};

#endif // _GENERICHIDHOST_H_
