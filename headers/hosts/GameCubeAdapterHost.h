/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _GAMECUBEADAPTERHOST_H_
#define _GAMECUBEADAPTERHOST_H_

#include "hosts/ControllerHost.h"

//
// Nintendo's GameCube controller adapter for Wii U and Switch, and the
// adapters that copy it. Uses the first port with a controller in it.
//
class GameCubeAdapterHost : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
private:
    static constexpr uint8_t PORT_COUNT = 4;
    static constexpr uint8_t NO_PORT = 0xFF;

    uint8_t _port = NO_PORT;
    bool _receiving = false;
    bool _rumbling = false;
    uint32_t _lastStart = 0;
};

#endif // _GAMECUBEADAPTERHOST_H_
