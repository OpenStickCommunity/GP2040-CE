#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(XGear) {
    .name = "XGear",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x0E6F, 0x0003} },
};
