#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_N3) {
    .name = "Hori Real Arcade Pro N3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x003D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b10,rightshoulder:b5,lefttrigger:b11,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b4,rightstick:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
