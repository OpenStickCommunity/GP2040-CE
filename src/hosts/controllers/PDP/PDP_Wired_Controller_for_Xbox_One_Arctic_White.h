#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Arctic_White) {
    .name = "PDP Wired Controller for Xbox One - Arctic White",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A3}, {0x0E6F, 0x02B1} },
};
