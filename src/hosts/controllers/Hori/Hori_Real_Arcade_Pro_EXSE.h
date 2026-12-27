#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_EXSE) {
    .name = "Hori Real Arcade Pro EXSE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x0016} },
};
