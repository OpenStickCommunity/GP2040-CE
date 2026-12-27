#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_FightStick_TES_Plus) {
    .name = "Mad Catz FightStick TES+",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF042} },
};
