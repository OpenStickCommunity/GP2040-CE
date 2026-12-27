#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_DualShock_3_PS3) {
    .name = "Sony DualShock 3 (PS3)",
    .protocol = HostProtocol::PS3,
    .ids = { {0x054C, 0x0268} },
};
