#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Bigben_PS3_Controller_146B_0301) {
    .name = "Bigben PS3 Controller (146B:0301)",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0301} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
