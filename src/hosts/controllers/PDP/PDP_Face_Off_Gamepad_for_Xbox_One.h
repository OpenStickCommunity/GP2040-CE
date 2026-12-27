#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Face_Off_Gamepad_for_Xbox_One) {
    .name = "PDP Face-Off Gamepad for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x013B} },
};
