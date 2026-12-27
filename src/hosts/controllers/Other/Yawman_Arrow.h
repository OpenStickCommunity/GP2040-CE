#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Yawman_Arrow) {
    .name = "Yawman Arrow",
    .protocol = HostProtocol::HID,
    .ids = { {0x362C, 0x0001} },
    .mapping =
        "a:b4,b:b5,x:b1,y:b2,leftshoulder:b10,rightshoulder:b8,lefttrigger:-a4,righttrigger:+a4,"
        "back:b6,start:b3,leftstick:b0,rightstick:b9,paddle1:b11,paddle2:b12,"
        "dpup:b13,dpdown:b15,dpleft:b14,dpright:b16,"
        "leftx:a0,lefty:a1,+rightx:h0.2,-rightx:h0.8,+righty:h0.4,-righty:h0.1",
    .windowsAxes = true,
};
