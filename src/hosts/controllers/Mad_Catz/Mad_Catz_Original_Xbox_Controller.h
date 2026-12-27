#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Original_Xbox_Controller) {
    .name = "Mad Catz Original Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x0738, 0x4516}, {0x0738, 0x4526}, {0x0738, 0x4536} },
};
