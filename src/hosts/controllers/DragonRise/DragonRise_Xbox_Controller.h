#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Xbox_Controller) {
    .name = "DragonRise Xbox Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0079, 0x18A1} },
};
