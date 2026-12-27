#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Speedlink_6555) {
    .name = "Speedlink 6555",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0802} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:-a4,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
