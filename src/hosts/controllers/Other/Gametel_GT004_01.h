#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gametel_GT004_01) {
    .name = "Gametel GT004 01",
    .protocol = HostProtocol::HID,
    .ids = { {0x25B6, 0x0001} },
    .mapping =
        "a:b3,b:b0,x:b1,y:b2,leftshoulder:b4,rightshoulder:b5,"
        "start:b7,"
        "dpup:b11,dpdown:b10,dpleft:b9,dpright:b8",
    .windowsAxes = true,
};
