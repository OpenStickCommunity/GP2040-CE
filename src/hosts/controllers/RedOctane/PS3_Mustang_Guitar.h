#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Mustang_Guitar) {
    .name = "PS3 Mustang Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x2430} },
};
