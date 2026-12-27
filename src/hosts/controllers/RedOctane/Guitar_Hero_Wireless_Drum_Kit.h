#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Guitar_Hero_Wireless_Drum_Kit) {
    .name = "Guitar Hero Wireless Drum Kit",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x02A8} },
};
