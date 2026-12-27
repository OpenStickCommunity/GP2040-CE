#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Firestorm_D3) {
    .name = "Firestorm D3",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0213} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
