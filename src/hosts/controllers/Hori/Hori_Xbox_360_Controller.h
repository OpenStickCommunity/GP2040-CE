#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Xbox_360_Controller) {
    .name = "Hori Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x00A4}, {0x0F0D, 0x00B1} },
};
