#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Impact_Black) {
    .name = "Impact Black",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0314} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
