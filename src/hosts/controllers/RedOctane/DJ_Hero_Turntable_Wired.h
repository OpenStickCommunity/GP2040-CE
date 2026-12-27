#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DJ_Hero_Turntable_Wired) {
    .name = "DJ Hero Turntable (Wired)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x1715} },
};
