#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_P4_Wired_Gamepad) {
    .name = "Zeroplus P4 Wired Gamepad",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x0E13} },
};
