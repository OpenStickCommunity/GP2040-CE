#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Xbox_360_Controller) {
    .name = "Generic Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x03EB, 0xFF01}, {0x1345, 0x6006} },
};
