#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries_Free) {
    .name = "SteelSeries Free",
    .protocol = HostProtocol::HID,
    .ids = { {0x1038, 0x1412} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b12,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
