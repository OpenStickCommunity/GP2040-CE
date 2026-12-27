#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ROG_Chakram_Core) {
    .name = "ROG Chakram Core",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x1958} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
