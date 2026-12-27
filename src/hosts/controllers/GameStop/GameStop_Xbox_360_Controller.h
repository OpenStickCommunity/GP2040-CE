#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameStop_Xbox_360_Controller) {
    .name = "GameStop Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0201} },
};
