#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_Switch) {
    .name = "Horipad Switch",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x00DC} },
};
