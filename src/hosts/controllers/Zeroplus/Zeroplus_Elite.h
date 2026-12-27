#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_Elite) {
    .name = "Zeroplus Elite",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x1CF6} },
};
