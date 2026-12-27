#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Wii_Classic_Adapter) {
    .name = "Mayflash Wii Classic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x03E8} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b10,"
        "dpup:b11,dpdown:b13,dpleft:b12,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
