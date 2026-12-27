#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One_Blu_merang) {
    .name = "PDP Rock Candy Wired Controller for Xbox One - Blu-merang",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02CD} },
};
