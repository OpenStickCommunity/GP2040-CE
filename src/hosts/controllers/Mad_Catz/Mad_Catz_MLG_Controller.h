#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_MLG_Controller) {
    .name = "Mad Catz MLG Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF023} },
};
