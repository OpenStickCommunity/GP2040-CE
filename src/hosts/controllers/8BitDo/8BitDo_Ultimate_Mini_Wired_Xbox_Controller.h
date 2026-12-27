#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_Mini_Wired_Xbox_Controller) {
    .name = "8BitDo Ultimate Mini Wired Xbox Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2DC8, 0x2019} },
};
