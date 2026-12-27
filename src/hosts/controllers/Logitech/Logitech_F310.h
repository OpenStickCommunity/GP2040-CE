#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_F310) {
    .name = "Logitech F310",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x046D, 0xC21D} },
};
