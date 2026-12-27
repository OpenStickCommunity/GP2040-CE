#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logic3_Xbox_360) {
    .name = "Logic3 (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0301}, {0x0E6F, 0x0401} },
};
