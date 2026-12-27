#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB1_Drums) {
    .name = "Wii RB1 Drums",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x0005} },
};
