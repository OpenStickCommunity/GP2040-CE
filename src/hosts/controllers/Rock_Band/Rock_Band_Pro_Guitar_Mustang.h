#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_Pro_Guitar_Mustang) {
    .name = "Rock Band Pro Guitar (Mustang)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1430} },
};
