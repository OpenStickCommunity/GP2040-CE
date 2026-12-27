#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Micro_Grip_P3) {
    .name = "Sanwa Micro Grip P3",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5043} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
