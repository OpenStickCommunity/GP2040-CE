#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Precision_Bass_Guitar) {
    .name = "Mad Catz Precision Bass Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x9806} },
};
