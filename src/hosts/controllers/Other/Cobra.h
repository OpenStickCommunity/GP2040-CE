#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cobra) {
    .name = "Cobra",
    .protocol = HostProtocol::PS4,
    .ids = { {0x7545, 0x0104} },
};
