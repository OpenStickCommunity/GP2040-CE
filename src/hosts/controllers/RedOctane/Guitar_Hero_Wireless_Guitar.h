#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Guitar_Hero_Wireless_Guitar) {
    .name = "Guitar Hero Wireless Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x02A7} },
};
