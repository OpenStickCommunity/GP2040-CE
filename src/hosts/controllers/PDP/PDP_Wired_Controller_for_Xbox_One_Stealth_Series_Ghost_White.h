#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Ghost_White) {
    .name = "PDP Wired Controller for Xbox One - Stealth Series Ghost White",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A5}, {0x0E6F, 0x02AE} },
};
