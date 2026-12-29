/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// One mode or version of a USB controller, see src/hosts/controllers/README.md

#ifndef _HOSTCONTROLLER_H_
#define _HOSTCONTROLLER_H_

#include <cstddef>
#include <cstdint>

#include "hosts/HidMapping.h"

enum class HostProtocol : uint8_t {
    None,

    Xbox360,            // Also every "XInput mode" controller
    Xbox360Wireless,
    XboxOne,
    XboxOriginal,

    HID,
    PS3,                // Genuine DualShock 3 / Sixaxis only
    PS4,
    PS5,
    SwitchPro,
    GameCubeAdapter,
    Stadia,
    SInput,
    SteamController,    // 2015
    SteamController2,   // 2026
    DrivingForce,
    Ultrastik360,
};

struct HostControllerId {
    uint16_t vid = 0;
    uint16_t pid = 0;
};

struct HostController {
    static constexpr size_t MAX_IDS = 64;

    const char * name;
    HostProtocol protocol;
    HostControllerId ids[MAX_IDS];

    // HostProtocol::HID only. Leave it out to use the automatic layout.
    HidMapping mapping {};

    // The mapping was recorded on Windows, which numbers some axes differently
    bool windowsAxes = false;
};

#define HOST_CONTROLLER(ID) static constexpr HostController HostController_##ID

#endif // _HOSTCONTROLLER_H_
