#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Advantage_Xbox_Series_Controller) {
    .name = "PowerA Advantage Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x4005} },
};
