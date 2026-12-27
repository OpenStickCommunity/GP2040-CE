#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_PS4_Controller) {
    .name = "Zeroplus PS4 Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x2E18} },
};
