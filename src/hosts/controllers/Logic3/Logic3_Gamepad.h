#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logic3_Gamepad) {
    .name = "Logic3 Gamepad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0xF501} },
};
