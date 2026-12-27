/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _DRIVINGFORCEHOST_H_
#define _DRIVINGFORCEHOST_H_

#include "hosts/ControllerHost.h"

//
// Logitech wheels in Driving Force compatibility mode (046D:C294). Asks the
// wheel to switch to Driving Force GT mode. Wheels that can do that come back
// with another product ID, the rest are decoded here.
//
class DrivingForceHost : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
};

#endif // _DRIVINGFORCEHOST_H_
