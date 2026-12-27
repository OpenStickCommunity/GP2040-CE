#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PlayStation_Adapter) {
    .name = "PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0x0003} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a3",
};
