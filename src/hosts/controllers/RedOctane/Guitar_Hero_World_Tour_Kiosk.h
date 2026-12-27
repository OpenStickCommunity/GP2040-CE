#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Guitar_Hero_World_Tour_Kiosk) {
    .name = "Guitar Hero World Tour Kiosk",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x4734} },
};
