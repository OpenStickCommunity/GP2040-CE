#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Xbox_360_Wireless_Racing_Wheel) {
    .name = "Xbox 360 Wireless Racing Wheel",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x045E, 0x02A2} },
};
