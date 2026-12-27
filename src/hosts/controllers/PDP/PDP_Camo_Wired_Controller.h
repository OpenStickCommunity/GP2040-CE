#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Camo_Wired_Controller) {
    .name = "PDP Camo Wired Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0261} },
};
