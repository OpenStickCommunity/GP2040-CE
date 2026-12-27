#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_S) {
    .name = "Hori Real Arcade Pro S",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00D8} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b9,rightshoulder:b10,lefttrigger:a4,righttrigger:a5,"
        "back:b4,start:b6,leftstick:b7,rightstick:b8,"
        "dpup:b11,dpdown:b12,dpleft:b13,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
