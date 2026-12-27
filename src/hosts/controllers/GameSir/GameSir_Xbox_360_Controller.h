#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_Xbox_360_Controller) {
    .name = "GameSir Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x3537, 0x103E} },
};
