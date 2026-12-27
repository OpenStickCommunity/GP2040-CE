#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_360_Controller) {
    .name = "Microsoft Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x045E, 0x028E}, {0x045E, 0x028F} },
};
