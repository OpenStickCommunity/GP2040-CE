#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Keio) {
    .name = "Keio",
    .protocol = HostProtocol::HID,
    .ids = { {0x8282, 0x8001} },
    .mapping =
        "a:b4,b:b5,x:b0,y:b1,leftshoulder:b2,rightshoulder:b6,lefttrigger:b3,righttrigger:b7,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
