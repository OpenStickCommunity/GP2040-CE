#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB3_Mustang_Guitar) {
    .name = "Wii RB3 Mustang Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x3430} },
};
