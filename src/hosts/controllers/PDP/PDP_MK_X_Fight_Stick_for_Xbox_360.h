#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_MK_X_Fight_Stick_for_Xbox_360) {
    .name = "PDP MK X Fight Stick for Xbox 360",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0143} },
};
