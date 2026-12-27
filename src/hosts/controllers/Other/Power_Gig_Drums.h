#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Power_Gig_Drums) {
    .name = "Power Gig Drums",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2068, 0x0002} },
};
