#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(MLG_Fightstick_TE) {
    .name = "MLG Fightstick TE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF03E} },
};
