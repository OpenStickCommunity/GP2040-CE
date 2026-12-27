#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_DualShock_4) {
    .name = "Sony DualShock 4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x054C, 0x05C4}, {0x054C, 0x09CC} },
};
