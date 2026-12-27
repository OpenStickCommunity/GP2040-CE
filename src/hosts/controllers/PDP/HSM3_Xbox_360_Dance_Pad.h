#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(HSM3_Xbox_360_Dance_Pad) {
    .name = "HSM3 Xbox 360 Dance Pad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0105} },
};
