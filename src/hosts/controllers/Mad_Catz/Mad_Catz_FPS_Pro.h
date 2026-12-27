#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_FPS_Pro) {
    .name = "Mad Catz FPS Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF027} },
};
