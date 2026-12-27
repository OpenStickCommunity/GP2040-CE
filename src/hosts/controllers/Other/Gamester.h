#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gamester) {
    .name = "Gamester",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x0E4C, 0x3510} },
};
