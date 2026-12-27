#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_2_Wireless_Guitar) {
    .name = "Rock Band 2 Wireless Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x02A6} },
};
