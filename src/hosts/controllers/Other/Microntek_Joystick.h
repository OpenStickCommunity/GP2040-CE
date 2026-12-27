#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microntek_Joystick) {
    .name = "Microntek Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0078, 0x0006} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};
