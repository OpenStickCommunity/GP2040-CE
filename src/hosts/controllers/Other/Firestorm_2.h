#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Firestorm_2) {
    .name = "Firestorm 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x9903} },
    .mapping =
        "a:b2,b:b4,x:b3,y:b5,leftshoulder:b6,rightshoulder:b8,lefttrigger:b7,righttrigger:b9,"
        "back:b11,start:b1,leftstick:b10,rightstick:b0,"
        "leftx:a0,lefty:a1",
};
