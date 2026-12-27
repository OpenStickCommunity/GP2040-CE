#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_Airflo_wired_Controller) {
    .name = "PowerA Xbox Airflo wired Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x15E4, 0x3F0A}, {0x24C6, 0x5303} },
};
