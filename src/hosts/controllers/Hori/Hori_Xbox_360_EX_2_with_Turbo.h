#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Xbox_360_EX_2_with_Turbo) {
    .name = "Hori Xbox 360 EX 2 with Turbo",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5500} },
};
