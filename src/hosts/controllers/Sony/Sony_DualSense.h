#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_DualSense) {
    .name = "Sony DualSense",
    .protocol = HostProtocol::PS5,
    .ids = { {0x054C, 0x0CE6} },
};
