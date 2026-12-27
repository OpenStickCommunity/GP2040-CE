#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_Nintendo_Switch_Controller_0F0D_00C1) {
    .name = "Horipad Nintendo Switch Controller (0F0D:00C1)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00C1} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
