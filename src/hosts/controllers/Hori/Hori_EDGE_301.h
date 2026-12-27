#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_EDGE_301) {
    .name = "Hori EDGE 301",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x006D} },
};
