#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DJ_Hero_Turntable_Wireless) {
    .name = "DJ Hero Turntable (Wireless)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x1705} },
};
