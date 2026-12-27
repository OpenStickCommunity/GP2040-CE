#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ION_Drum_Rocker) {
    .name = "ION Drum Rocker",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x0130} },
};
