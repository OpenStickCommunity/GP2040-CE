#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Moga_Pro_20D6_0DAD) {
    .name = "Moga Pro (20D6:0DAD)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x0DAD} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Moga_Pro_20D6_6271) {
    .name = "Moga Pro (20D6:6271)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x6271} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b9,start:b6,leftstick:b7,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
