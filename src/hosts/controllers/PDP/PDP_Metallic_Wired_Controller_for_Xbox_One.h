#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Metallic_Wired_Controller_for_Xbox_One) {
    .name = "PDP Metallic Wired Controller for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x015F} },
};
