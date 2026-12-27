#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Guitar_Hero_Live_Guitar) {
    .name = "Guitar Hero Live Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x070B} },
};
