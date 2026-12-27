#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Technology_Innovation_PS2_Adapter) {
    .name = "Technology Innovation PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x22BA, 0x0107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};
