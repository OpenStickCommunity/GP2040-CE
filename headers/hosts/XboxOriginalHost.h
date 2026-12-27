/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _XBOXORIGINALHOST_H_
#define _XBOXORIGINALHOST_H_

#include "hosts/ControllerHost.h"

class XboxOriginalHost : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
private:
    Rumble _shownRumble;
};

#endif // _XBOXORIGINALHOST_H_
