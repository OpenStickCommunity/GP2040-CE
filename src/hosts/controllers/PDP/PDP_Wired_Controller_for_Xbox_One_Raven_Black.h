#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Raven_Black) {
    .name = "PDP Wired Controller for Xbox One - Raven Black",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02B0} },
};
