#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_MK_X_Fight_Pad_for_Xbox_One) {
    .name = "PDP MK X Fight Pad for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0145} },
};
