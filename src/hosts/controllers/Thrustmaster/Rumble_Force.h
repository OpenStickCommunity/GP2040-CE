#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rumble_Force) {
    .name = "Rumble Force",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD001} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
