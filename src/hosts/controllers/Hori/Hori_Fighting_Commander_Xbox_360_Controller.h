#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Commander_Xbox_360_Controller) {
    .name = "Hori Fighting Commander Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x0086}, {0x0F0D, 0x00BA} },
};
