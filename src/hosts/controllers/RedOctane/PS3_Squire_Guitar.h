#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Squire_Guitar) {
    .name = "PS3 Squire Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x2530} },
};
