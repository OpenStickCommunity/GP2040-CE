#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Candy_Xbox_360) {
    .name = "Rock Candy (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x011F} },
};
