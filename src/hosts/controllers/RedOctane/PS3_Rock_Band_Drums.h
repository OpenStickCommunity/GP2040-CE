#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Rock_Band_Drums) {
    .name = "PS3 Rock Band Drums",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x0210} },
};
