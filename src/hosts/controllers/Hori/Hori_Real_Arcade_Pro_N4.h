#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_N4) {
    .name = "Hori Real Arcade Pro N4",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x00AE} },
};
