#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Gamepad2) {
    .name = "Mad Catz Gamepad2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF902} },
};
