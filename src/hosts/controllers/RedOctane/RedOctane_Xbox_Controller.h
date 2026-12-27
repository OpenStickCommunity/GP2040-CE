#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RedOctane_Xbox_Controller) {
    .name = "RedOctane Xbox Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x1430, 0x0719} },
};
