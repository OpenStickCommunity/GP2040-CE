#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Victrix_Pro_Fight_Stick) {
    .name = "PDP Victrix Pro Fight Stick",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0205} },
};
