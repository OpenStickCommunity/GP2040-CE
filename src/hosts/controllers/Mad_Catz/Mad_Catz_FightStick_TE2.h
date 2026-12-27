#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_FightStick_TE2) {
    .name = "Mad Catz FightStick TE2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF080} },
};
