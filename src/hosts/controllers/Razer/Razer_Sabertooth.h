#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Sabertooth) {
    .name = "Razer Sabertooth",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1689, 0xFE00}, {0x24C6, 0x5D04} },
};
