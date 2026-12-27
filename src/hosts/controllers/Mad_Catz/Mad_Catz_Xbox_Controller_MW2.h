#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Xbox_Controller_MW2) {
    .name = "Mad Catz Xbox Controller - MW2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0xB726} },
};
