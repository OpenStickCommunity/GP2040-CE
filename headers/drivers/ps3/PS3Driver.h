/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _PS3_DRIVER_H_
#define _PS3_DRIVER_H_

#include "gpdriver.h"
#include "drivers/ps3/PS3Descriptors.h"

class PS3Driver : public GPDriver {
public:
    virtual void initialize();
    virtual bool process(Gamepad * gamepad);
    virtual void initializeAux() {}
    virtual void processAux() {}
    virtual uint16_t get_report(uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen);
    virtual void set_report(uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize);
    virtual bool vendor_control_xfer_cb(uint8_t rhport, uint8_t stage, tusb_control_request_t const *request);
    virtual const uint16_t * get_descriptor_string_cb(uint8_t index, uint16_t langid);
    virtual const uint8_t * get_descriptor_device_cb();
    virtual const uint8_t * get_hid_descriptor_report_cb(uint8_t itf) ;
    virtual const uint8_t * get_descriptor_configuration_cb(uint8_t index);
    virtual const uint8_t * get_descriptor_device_qualifier_cb();
    virtual uint16_t GetJoystickMidValue();
    virtual USBListener * get_usb_auth_listener() { return nullptr; }
private:
    static bool ds3ControlTransfer(uint8_t rhport, uint8_t stage, tusb_control_request_t const *request);
    bool writeDs3FeatureReply(uint8_t reportId, uint8_t *reply) const;

    uint8_t last_report[CFG_TUD_ENDPOINT0_SIZE] = { };
    uint32_t analogSchedulingProfile = UINT32_MAX;
    bool analogSchedulingAllowed = false;
    PS3Report ps3Report;
    PS3ReportAlt ps3ReportAlt;
    PS3WheelReport ps3WheelReport;
    PS3Features ps3Features;
    uint8_t lastFeatures[PS3_FEATURES_SIZE] = { };
    PS3BTInfo ps3BTInfo;

    // this is an identification byte from the H2D 0xEF feature report that needs to be the same 
    // in multiple D2H reports for the controller to function
    uint8_t efByte;

    InputModeDeviceType deviceType;
    uint8_t deviceDescriptor[sizeof(ps3_device_descriptor)];

    GamepadButtonMapping *buttonFretGreen;
    GamepadButtonMapping *buttonFretRed;
    GamepadButtonMapping *buttonFretYellow;
    GamepadButtonMapping *buttonFretBlue;
    GamepadButtonMapping *buttonFretOrange;
    GamepadButtonMapping *buttonWhammy;
    GamepadButtonMapping *buttonPickup;
    GamepadButtonMapping *buttonTilt;

    GamepadButtonMapping *buttonDrumPadRed;
    GamepadButtonMapping *buttonDrumPadBlue;
    GamepadButtonMapping *buttonDrumPadYellow;
    GamepadButtonMapping *buttonDrumPadGreen;
    GamepadButtonMapping *buttonCymbalYellow;
    GamepadButtonMapping *buttonCymbalBlue;
    GamepadButtonMapping *buttonCymbalGreen;

    GamepadButtonMapping *buttonShiftUp;
    GamepadButtonMapping *buttonShiftDown;
    GamepadButtonMapping *buttonGas;
    GamepadButtonMapping *buttonBrake;
    GamepadButtonMapping *buttonSteerLeft;
    GamepadButtonMapping *buttonSteerRight;
    GamepadButtonMapping *buttonPlus;
    GamepadButtonMapping *buttonMinus;
    GamepadButtonMapping *buttonDialDown;
    GamepadButtonMapping *buttonDialUp;
    GamepadButtonMapping *buttonDialEnter;
};

#endif // _PS3_DRIVER_H_
