#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(P4_Gamepad) {
    .name = "P4 Gamepad",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x0EF6} },
};
