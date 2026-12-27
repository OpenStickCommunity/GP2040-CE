#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Super_Racer) {
    .name = "Super Racer",
    .protocol = HostProtocol::HID,
    .ids = { {0x1234, 0x0013} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b5,rightshoulder:b4,lefttrigger:b6,righttrigger:b7,"
        "back:b8,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
