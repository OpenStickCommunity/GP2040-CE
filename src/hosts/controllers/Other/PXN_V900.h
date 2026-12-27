#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PXN_V900) {
    .name = "PXN V900",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x11FF, 0x0511} },
};
