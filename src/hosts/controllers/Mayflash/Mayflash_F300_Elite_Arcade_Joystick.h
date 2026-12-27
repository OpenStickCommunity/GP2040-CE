#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_F300_Elite_Arcade_Joystick) {
    .name = "Mayflash F300 Elite Arcade Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x0039} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
