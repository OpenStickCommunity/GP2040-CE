#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Acteck_AGJ_3200) {
    .name = "Acteck AGJ 3200",
    .protocol = HostProtocol::HID,
    .ids = { {0x19FA, 0xFFF0} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
