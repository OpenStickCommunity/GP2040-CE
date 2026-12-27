#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB2_Guitar) {
    .name = "Wii RB2 Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x3010} },
};
