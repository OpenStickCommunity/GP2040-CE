#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_P4) {
    .name = "Zeroplus P4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x0E10}, {0x0C12, 0x1E10} },
};
