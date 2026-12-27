#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DualForce) {
    .name = "DualForce",
    .protocol = HostProtocol::HID,
    .ids = { {0x11FF, 0x3331} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
