#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_One) {
    .name = "Horipad One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0F0D, 0x0067} },
};
