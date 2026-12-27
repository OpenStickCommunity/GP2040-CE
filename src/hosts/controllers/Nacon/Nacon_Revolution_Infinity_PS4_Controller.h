#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Revolution_Infinity_PS4_Controller) {
    .name = "Nacon Revolution Infinity PS4 Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D10} },
};
