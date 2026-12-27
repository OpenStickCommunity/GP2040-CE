#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_MicroCon_Gamepad) {
    .name = "Mad Catz MicroCon Gamepad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x4736} },
};
