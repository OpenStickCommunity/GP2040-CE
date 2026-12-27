#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Rock_Band_Keyboard) {
    .name = "PS3 Rock Band Keyboard",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x2330} },
};
