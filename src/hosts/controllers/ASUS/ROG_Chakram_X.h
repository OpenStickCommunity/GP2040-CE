#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ROG_Chakram_X) {
    .name = "ROG Chakram X",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x1A18}, {0x0B05, 0x1A1A}, {0x0B05, 0x1A1C} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
