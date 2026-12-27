#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Wireless_Precision_Bass_Guitar) {
    .name = "Mad Catz Wireless Precision Bass Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x02AB} },
};
