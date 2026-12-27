#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tron_Xbox_360_Controller) {
    .name = "Tron Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF903} },
};
