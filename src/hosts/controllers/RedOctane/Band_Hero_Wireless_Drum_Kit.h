#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Band_Hero_Wireless_Drum_Kit) {
    .name = "Band Hero Wireless Drum Kit",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x0805} },
};
