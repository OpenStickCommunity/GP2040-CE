#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Power_Gig_Guitar) {
    .name = "Power Gig Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2068, 0x0001} },
};
