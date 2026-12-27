#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Candy_Controller) {
    .name = "Rock Candy Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0xFAFE} },
};
