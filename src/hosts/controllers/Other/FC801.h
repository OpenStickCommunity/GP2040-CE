#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(FC801) {
    .name = "FC801",
    .protocol = HostProtocol::HID,
    .ids = { {0x0411, 0x00C6} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
