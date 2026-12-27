#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_Series_X_Midnight_Blue) {
    .name = "PDP Xbox Series X Midnight Blue",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02D9} },
};
