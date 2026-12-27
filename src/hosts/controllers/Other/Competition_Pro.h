#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Competition_Pro) {
    .name = "Competition Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x040B, 0x6533} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
};
