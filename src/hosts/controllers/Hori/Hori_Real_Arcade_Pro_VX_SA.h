#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_VX_SA) {
    .name = "Hori Real Arcade Pro VX-SA",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5501} },
};
