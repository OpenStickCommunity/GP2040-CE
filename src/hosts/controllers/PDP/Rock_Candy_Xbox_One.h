#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Candy_Xbox_One) {
    .name = "Rock Candy (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0146} },
};
