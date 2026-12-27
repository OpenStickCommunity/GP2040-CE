#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Fightpad_TE) {
    .name = "Mad Catz Fightpad TE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF038} },
};
