/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _DUALSHOCK3HOST_H_
#define _DUALSHOCK3HOST_H_

#include "hosts/ControllerHost.h"

//
// Genuine DualShock 3 / Sixaxis and the PS Move navigation controller. These
// send nothing until two feature reports have been read.
//
class DualShock3Host : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
private:
    static constexpr uint8_t OUTPUT_SIZE = 35;

    enum class Step : uint8_t { ReadPairing, ReadState, Ready };

    void fillOutput(uint8_t player, const Rumble & rumble);

    Step _step = Step::ReadPairing;
    uint32_t _lastRequest = 0;
    uint8_t _shownPlayer = 0;
    Rumble _shownRumble;

    // Used by control transfers that finish after update() returns
    uint8_t _transfer[OUTPUT_SIZE];
};

#endif // _DUALSHOCK3HOST_H_
