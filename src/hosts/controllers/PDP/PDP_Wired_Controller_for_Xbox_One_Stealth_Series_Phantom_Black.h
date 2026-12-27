#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Phantom_Black) {
    .name = "PDP Wired Controller for Xbox One - Stealth Series Phantom Black",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A4}, {0x0E6F, 0x02AD} },
};
