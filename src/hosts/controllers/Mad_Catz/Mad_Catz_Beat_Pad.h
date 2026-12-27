#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Beat_Pad) {
    .name = "Mad Catz Beat Pad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x4740} },
};
