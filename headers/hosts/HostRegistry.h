/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _HOSTREGISTRY_H_
#define _HOSTREGISTRY_H_

#include "hosts/HostController.h"

// Some devices use the same ID for both
enum class HostTransport : uint8_t { XInput, HID };

constexpr HostTransport hostTransport(HostProtocol protocol) {
    switch ( protocol ) {
        case HostProtocol::Xbox360:
        case HostProtocol::Xbox360Wireless:
        case HostProtocol::XboxOne:
        case HostProtocol::XboxOriginal:
            return HostTransport::XInput;
        default:
            return HostTransport::HID;
    }
}

struct HostMatch {
    static constexpr uint16_t NO_LAYOUT = 0xFFFF;

    HostProtocol protocol = HostProtocol::None;
    bool windowsAxes = false;
    uint16_t layout = NO_LAYOUT;
};

namespace HostRegistry {
    // HID only, Xbox controllers are identified by their USB interface
    HostMatch find(uint16_t vid, uint16_t pid);

    // Returns the number of bindings
    uint8_t loadBindings(const HostMatch & match, HidBinding (&bindings)[HidMapping::MAX_BINDINGS]);
}

#endif // _HOSTREGISTRY_H_
