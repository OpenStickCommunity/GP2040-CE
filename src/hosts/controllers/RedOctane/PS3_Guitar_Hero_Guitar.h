#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Guitar_Hero_Guitar) {
    .name = "PS3 Guitar Hero Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x0100} },
};
