#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Duke) {
    .name = "Hyperkin Duke",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2E24, 0x0652}, {0x2E24, 0x1618} },
};
