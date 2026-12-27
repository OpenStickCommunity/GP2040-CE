#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Fightpad) {
    .name = "Mad Catz Fightpad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF028}, {0x1BAD, 0xF02E} },
};
