#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_4_FPS) {
    .name = "Horipad 4 FPS",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x0055} },
};
