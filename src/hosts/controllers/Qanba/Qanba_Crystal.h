#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Crystal) {
    .name = "Qanba Crystal",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2200} },
};
