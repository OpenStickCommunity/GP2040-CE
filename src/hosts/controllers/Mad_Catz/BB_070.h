#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BB_070) {
    .name = "BB 070",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF901} },
};
