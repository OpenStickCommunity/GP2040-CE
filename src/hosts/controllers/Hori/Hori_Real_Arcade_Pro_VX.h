#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_VX) {
    .name = "Hori Real Arcade Pro VX",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x001B}, {0x1BAD, 0xF502} },
};
