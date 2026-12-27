#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Wireless_Rock_Band_Guitar) {
    .name = "Mad Catz Wireless Rock Band Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x02A6} },
};
