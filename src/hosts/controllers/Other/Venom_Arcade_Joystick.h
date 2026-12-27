#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Venom_Arcade_Joystick_HID) {
    .name = "Venom Arcade Joystick (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x181A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Venom_Arcade_Joystick_PS4) {
    .name = "Venom Arcade Joystick (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0079, 0x181B} },
};
