#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Wii_U_Guitar_Hero_Live_Guitar) {
    .name = "PS3 / Wii U Guitar Hero Live Guitar",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x074B} },
};
