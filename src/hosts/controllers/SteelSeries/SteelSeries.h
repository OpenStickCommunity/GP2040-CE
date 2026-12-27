#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries) {
    .name = "SteelSeries",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1419} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,lefttrigger:b6,righttrigger:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
