#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Turtle_Beach_ReactR) {
    .name = "Turtle Beach ReactR",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x10F5, 0x7013} },
};
