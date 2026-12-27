#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(MortalKombat_FightStick) {
    .name = "MortalKombat FightStick",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF906} },
};
