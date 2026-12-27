#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Arcade_Stick) {
    .name = "Mayflash Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x2801} },
    .mapping =
        "a:b1,b:b2,x:b5,y:b6,leftshoulder:b0,rightshoulder:b3,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
