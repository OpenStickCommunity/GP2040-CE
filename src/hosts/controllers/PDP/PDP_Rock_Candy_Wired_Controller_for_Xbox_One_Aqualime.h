#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One_Aqualime) {
    .name = "PDP Rock Candy Wired Controller for Xbox One - Aqualime",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02CF} },
};
