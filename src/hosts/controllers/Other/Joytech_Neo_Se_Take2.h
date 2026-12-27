#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Joytech_Neo_Se_Take2) {
    .name = "Joytech Neo-Se Take2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x162E, 0xBEEF} },
};
