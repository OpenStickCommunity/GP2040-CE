#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_EX) {
    .name = "Hori Real Arcade Pro. EX",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF504} },
};
