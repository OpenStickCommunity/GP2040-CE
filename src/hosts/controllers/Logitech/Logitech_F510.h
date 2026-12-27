#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_F510) {
    .name = "Logitech F510",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x046D, 0xC21E} },
};
