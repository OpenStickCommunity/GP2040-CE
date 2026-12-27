/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _HOSTREGISTRY_H_
#define _HOSTREGISTRY_H_

#include "hosts/HostController.h"

// Vendor-class controllers and HID controllers are looked up separately, since
// some devices use the same IDs for both.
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

// Lookup result. protocol is None if the controller is not listed.
struct HostMatch {
    HostProtocol protocol = HostProtocol::None;
    const HidBinding * bindings = nullptr;
    uint8_t bindingCount = 0;
    bool windowsAxes = false;
};

namespace HostRegistry {
    HostMatch find(HostTransport transport, uint16_t vid, uint16_t pid);
    size_t size();
}

#endif // _HOSTREGISTRY_H_
