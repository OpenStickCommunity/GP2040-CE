#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB1_Guitar) {
    .name = "Wii RB1 Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x0004} },
};
