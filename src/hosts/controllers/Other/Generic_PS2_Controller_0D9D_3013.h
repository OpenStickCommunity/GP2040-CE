#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_PS2_Controller_0D9D_3013) {
    .name = "Generic PS2 Controller (0D9D:3013)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0D9D, 0x3013} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
