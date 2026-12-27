#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cyborg) {
    .name = "Cyborg",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0xCB02} },
};
