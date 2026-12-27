#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Mirrors_Edge_Wired_Controller_for_Xbox_One) {
    .name = "PDP Mirror's Edge Wired Controller for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x015D} },
};
