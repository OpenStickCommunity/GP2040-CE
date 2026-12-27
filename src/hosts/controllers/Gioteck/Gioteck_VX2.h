#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gioteck_VX2_25F0_83C3) {
    .name = "Gioteck VX2 (25F0:83C3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x25F0, 0x83C3} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Gioteck_VX2_25F0_83C4) {
    .name = "Gioteck VX2 (25F0:83C4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x25F0, 0x83C4} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
