#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Revolution_3_PS4_Controller) {
    .name = "Nacon Revolution 3 PS4 Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x146B, 0x0611} },
};
