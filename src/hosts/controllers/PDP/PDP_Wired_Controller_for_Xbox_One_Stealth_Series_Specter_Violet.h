#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Specter_Violet) {
    .name = "PDP Wired Controller for Xbox One - Stealth Series Specter Violet",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02CB} },
};
