#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_DJ_Hero_Turntable) {
    .name = "PS3 DJ Hero Turntable",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x0140} },
};
