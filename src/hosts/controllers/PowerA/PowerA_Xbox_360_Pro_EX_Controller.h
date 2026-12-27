#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_360_Pro_EX_Controller) {
    .name = "PowerA Xbox 360 Pro EX Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x530A} },
};
