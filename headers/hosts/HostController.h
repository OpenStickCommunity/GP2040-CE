/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// Describes one mode or version of a USB controller. Every file in
// src/hosts/controllers/ covers one controller and contains one or more of
// these. See src/hosts/controllers/README.md.

#ifndef _HOSTCONTROLLER_H_
#define _HOSTCONTROLLER_H_

#include <cstddef>
#include <cstdint>

#include "hosts/HidMapping.h"

enum class HostProtocol : uint8_t {
    None,

    Xbox360,            // Xbox 360 wired and every "XInput mode" controller
    Xbox360Wireless,
    XboxOne,
    XboxOriginal,

    HID,                // Any HID gamepad, described by .mapping
    PS3,                // DualShock 3 / Sixaxis (genuine protocol)
    PS4,
    PS5,
    SwitchPro,          // Switch Pro Controller (genuine protocol)
    GameCubeAdapter,
    Stadia,
    SInput,
    SteamController,    // Steam Controller (2015)
    SteamController2,   // Steam Controller (2026)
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

    // Set when the mapping was recorded on Windows. Windows numbers axes
    // differently on controllers that report their triggers as pedals.
    bool windowsAxes = false;
};

// The name is the file name without ".h". With several in one file, each adds
// its own ending, such as _PS4 or a USB ID.
#define HOST_CONTROLLER(ID) static constexpr HostController HostController_##ID

#endif // _HOSTCONTROLLER_H_
