#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Crimson_Red) {
    .name = "PDP Wired Controller for Xbox One - Crimson Red",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A2}, {0x0E6F, 0x02AB} },
};
