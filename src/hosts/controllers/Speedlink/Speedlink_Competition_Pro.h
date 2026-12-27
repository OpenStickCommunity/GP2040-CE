#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Speedlink_Competition_Pro) {
    .name = "Speedlink Competition Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x2217} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
