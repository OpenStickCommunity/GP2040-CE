#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thunderpad) {
    .name = "Thunderpad",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x046D, 0xCA88} },
};
