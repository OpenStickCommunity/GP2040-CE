#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Midnight_Blue) {
    .name = "PDP Wired Controller for Xbox One - Midnight Blue",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A0}, {0x0E6F, 0x02A9} },
};
