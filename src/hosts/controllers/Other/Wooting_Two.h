#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wooting_Two) {
    .name = "Wooting Two",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x03EB, 0xFF02} },
};
