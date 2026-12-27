#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Guitar_Hero_Drums) {
    .name = "PS3 Guitar Hero Drums",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x0120} },
};
