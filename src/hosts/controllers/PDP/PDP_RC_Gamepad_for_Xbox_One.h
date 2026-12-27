#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_RC_Gamepad_for_Xbox_One) {
    .name = "PDP RC Gamepad for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0346}, {0x0E6F, 0x0446} },
};
