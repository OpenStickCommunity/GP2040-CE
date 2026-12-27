#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_Gamepad_3) {
    .name = "Afterglow Gamepad 3",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0xFAFD} },
};
