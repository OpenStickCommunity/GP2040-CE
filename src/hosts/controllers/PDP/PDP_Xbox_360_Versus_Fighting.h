#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_360_Versus_Fighting) {
    .name = "PDP Xbox 360 Versus Fighting",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF904} },
};
