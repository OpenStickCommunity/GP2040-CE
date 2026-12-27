#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_Wireless_Bass_Guitar) {
    .name = "Rock Band Wireless Bass Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x02AB} },
};
