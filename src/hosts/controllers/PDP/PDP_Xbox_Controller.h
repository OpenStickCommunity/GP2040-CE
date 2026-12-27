#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_Controller) {
    .name = "PDP Xbox Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0152} },
};
