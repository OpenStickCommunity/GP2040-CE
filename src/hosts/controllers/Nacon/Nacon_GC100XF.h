#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_GC100XF) {
    .name = "Nacon GC100XF",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x11C9, 0x55F0} },
};
