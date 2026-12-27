#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller) {
    .name = "PDP Wired Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0262} },
};
