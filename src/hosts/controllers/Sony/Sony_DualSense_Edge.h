#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_DualSense_Edge) {
    .name = "Sony DualSense Edge",
    .protocol = HostProtocol::PS5,
    .ids = { {0x054C, 0x0DF2} },
};
