#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Snakebyte_Xbox_Series_Controller) {
    .name = "Snakebyte Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x294B, 0x3004} },
};
