#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_Pro_Guitar_Squire) {
    .name = "Rock Band Pro Guitar (Squire)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1530} },
};
