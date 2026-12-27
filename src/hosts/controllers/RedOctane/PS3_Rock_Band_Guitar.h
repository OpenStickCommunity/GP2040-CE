#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Rock_Band_Guitar) {
    .name = "PS3 Rock Band Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x0200} },
};
