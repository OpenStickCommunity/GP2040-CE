#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Xbox_360_Controller) {
    .name = "Nacon Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0602}, {0x146B, 0x0606} },
};
