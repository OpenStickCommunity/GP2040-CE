#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Brook_PS2_Adapter) {
    .name = "Brook PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0EF1} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b13,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
