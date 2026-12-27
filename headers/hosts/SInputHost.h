/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _SINPUTHOST_H_
#define _SINPUTHOST_H_

#include "hosts/ControllerHost.h"

//
// Controllers that use the open SInput format from Handheld Legend, which
// includes other GP2040-CE boards in SInput mode
//
class SInputHost : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
private:
    uint8_t _shownPlayer = 0;
    Rumble _shownRumble;
};

#endif // _SINPUTHOST_H_
