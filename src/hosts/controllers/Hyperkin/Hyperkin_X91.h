#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_X91) {
    .name = "Hyperkin X91",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2E24, 0x1688} },
};
