#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Xbox_360_Fightpad) {
    .name = "Mad Catz Xbox 360 Fightpad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x4728} },
};
