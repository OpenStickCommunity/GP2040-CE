#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nyko_Airflo_Xbox_Controller) {
    .name = "Nyko Airflo Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x0C12, 0x8802} },
};
