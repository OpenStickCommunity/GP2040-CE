#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Drone_2_Arcade_Joystick_PS5) {
    .name = "Qanba Drone 2 Arcade Joystick (PS5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2010} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Qanba_Drone_2_Arcade_Joystick_PS4) {
    .name = "Qanba Drone 2 Arcade Joystick (PS4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2012} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};
