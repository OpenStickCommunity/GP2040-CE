#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Pro_Ex_mini_PS3_Controller) {
    .name = "Pro Ex mini PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x319F}, {0x20D6, 0x57C7} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
