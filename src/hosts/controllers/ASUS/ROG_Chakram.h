#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ROG_Chakram) {
    .name = "ROG Chakram",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x18E3}, {0x0B05, 0x18E5} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
