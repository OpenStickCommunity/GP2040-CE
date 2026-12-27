#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Ultimarc_UltraStik_360_before_2015) {
    .name = "Ultimarc UltraStik 360 (before 2015)",
    .protocol = HostProtocol::Ultrastik360,
    .ids = { {0xD209, 0x0510}, {0xD209, 0x0511} },
};
