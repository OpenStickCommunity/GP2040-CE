#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Stick_EX2B) {
    .name = "Hori Fighting Stick EX2B",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF505} },
};
