#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_EXT2) {
    .name = "Horipad EXT2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF501} },
};
