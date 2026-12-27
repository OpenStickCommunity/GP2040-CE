#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Verdant_Green) {
    .name = "PDP Wired Controller for Xbox One - Verdant Green",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A1}, {0x0E6F, 0x02AA} },
};
