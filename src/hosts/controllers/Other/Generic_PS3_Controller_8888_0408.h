#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_PS3_Controller_8888_0408) {
    .name = "Generic PS3 Controller (8888:0408)",
    .protocol = HostProtocol::HID,
    .ids = { {0x8888, 0x0408} },
    .mapping =
        "a:b14,b:b13,x:b15,y:b12,leftshoulder:b10,rightshoulder:b11,lefttrigger:b8,righttrigger:b9,"
        "back:b0,start:b3,leftstick:b1,rightstick:b2,guide:b16,"
        "dpup:b4,dpdown:b6,dpleft:b7,dpright:b5,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
