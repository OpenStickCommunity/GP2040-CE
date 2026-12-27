#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Xenon) {
    .name = "Hyperkin Xenon",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2E24, 0x072E} },
};
