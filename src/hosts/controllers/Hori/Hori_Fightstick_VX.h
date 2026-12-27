#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fightstick_VX) {
    .name = "Hori Fightstick VX",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF503} },
};
