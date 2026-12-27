#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gioteck_PS3_Controller_25F0_C131) {
    .name = "Gioteck PS3 Controller (25F0:C131)",
    .protocol = HostProtocol::HID,
    .ids = { {0x25F0, 0xC131} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
