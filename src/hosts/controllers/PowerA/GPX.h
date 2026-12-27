#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GPX) {
    .name = "GPX",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5B02} },
};
