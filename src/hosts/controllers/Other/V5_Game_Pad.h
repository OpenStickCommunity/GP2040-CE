#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(V5_Game_Pad) {
    .name = "V5 Game Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x2888, 0x0503} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
