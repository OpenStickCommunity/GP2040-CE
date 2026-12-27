#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BF_One) {
    .name = "BF One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0164} },
};
