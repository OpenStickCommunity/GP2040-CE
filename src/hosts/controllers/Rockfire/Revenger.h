#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Revenger) {
    .name = "Revenger",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x6009} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b5,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
