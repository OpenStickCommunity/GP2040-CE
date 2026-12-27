#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RedOctane_Controller) {
    .name = "RedOctane Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0xF801} },
};
