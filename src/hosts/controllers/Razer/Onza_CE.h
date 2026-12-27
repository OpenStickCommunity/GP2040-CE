#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Onza_CE) {
    .name = "Onza CE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1689, 0xFD01} },
};
