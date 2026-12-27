#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_GamePad) {
    .name = "Mad Catz GamePad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xFA01} },
};
