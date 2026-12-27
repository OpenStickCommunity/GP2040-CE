#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(iBuffalo_AC02_Arcade_Joystick) {
    .name = "iBuffalo AC02 Arcade Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x000E} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b5,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1",
};
