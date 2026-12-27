#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Lynx) {
    .name = "Lynx",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x4556} },
};
