#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Battlefield_4_Gamepad) {
    .name = "PDP Battlefield 4 Gamepad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0133} },
};
