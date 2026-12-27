#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BDA_PS4_Fightpad) {
    .name = "BDA PS4 Fightpad",
    .protocol = HostProtocol::PS4,
    .ids = { {0x20D6, 0x792A} },
};
