#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_Gamepad_for_Xbox_360) {
    .name = "PDP Afterglow Gamepad for Xbox 360",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0313}, {0x0E6F, 0x0314}, {0x0E6F, 0x0338} },
};
