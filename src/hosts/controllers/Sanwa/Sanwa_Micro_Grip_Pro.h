#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Micro_Grip_Pro_11C0_5041) {
    .name = "Sanwa Micro Grip Pro (11C0:5041)",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5041} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Micro_Grip_Pro_1241_5045) {
    .name = "Sanwa Micro Grip Pro (1241:5045)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1241, 0x5045} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a1,righty:a2",
    .windowsAxes = true,
};
