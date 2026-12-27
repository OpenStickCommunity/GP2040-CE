#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Rock_Candy_Gamepad_for_Xbox_360) {
    .name = "PDP Rock Candy Gamepad for Xbox 360",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x021F} },
};
