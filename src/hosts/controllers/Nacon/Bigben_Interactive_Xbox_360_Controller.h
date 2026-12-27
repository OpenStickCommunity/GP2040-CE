#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Bigben_Interactive_Xbox_360_Controller) {
    .name = "Bigben Interactive Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0601} },
};
