#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Camo_Wired_Controller_for_Xbox_One) {
    .name = "PDP Camo Wired Controller for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0161} },
};
