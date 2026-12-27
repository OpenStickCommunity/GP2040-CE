#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Xbox_Controller) {
    .name = "Mayflash Xbox Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2F24, 0x002E}, {0x2F24, 0x0050} },
};
