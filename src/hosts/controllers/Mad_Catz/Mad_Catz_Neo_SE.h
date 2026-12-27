#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Neo_SE) {
    .name = "Mad Catz Neo SE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0xBEEF} },
};
