#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(iDroidCon) {
    .name = "iDroidCon",
    .protocol = HostProtocol::HID,
    .ids = { {0x0A5C, 0x8502} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b6,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
