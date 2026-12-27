#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SnakeByte_4S_PS4_Controller) {
    .name = "SnakeByte 4S PS4 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x1E1C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
