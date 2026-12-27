#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_FightStick_SoulCaliber) {
    .name = "Mad Catz FightStick SoulCaliber",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF03F} },
};
