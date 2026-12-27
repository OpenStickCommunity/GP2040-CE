#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_360_Controller) {
    .name = "PowerA Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0xFAFF} },
};
