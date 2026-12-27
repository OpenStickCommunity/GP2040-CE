#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Guitar_Hero_5_Guitar) {
    .name = "Guitar Hero 5 Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x0705} },
};
