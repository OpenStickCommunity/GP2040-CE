#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_Gamepad_1) {
    .name = "Afterglow Gamepad 1",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0xFAFC} },
};
