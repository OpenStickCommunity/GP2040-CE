#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_X4A_Xbox_Controller) {
    .name = "GameSir X4A Xbox Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x3537, 0x1104} },
};
