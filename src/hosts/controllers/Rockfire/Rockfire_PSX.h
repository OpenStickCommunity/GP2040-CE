#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rockfire_PSX) {
    .name = "Rockfire PSX",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2050} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
