#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB3_Keyboard) {
    .name = "Wii RB3 Keyboard",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x3330} },
};
