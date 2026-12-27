#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB2_Drums) {
    .name = "Wii RB2 Drums",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x3110} },
};
