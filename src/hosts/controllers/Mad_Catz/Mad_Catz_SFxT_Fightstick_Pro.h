#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_SFxT_Fightstick_Pro) {
    .name = "Mad Catz SFxT Fightstick Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF03A} },
};
