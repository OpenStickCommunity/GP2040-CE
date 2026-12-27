#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_Xbox_360_Controller) {
    .name = "Zeroplus Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0C12, 0x0EF8} },
};
