#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Firestorm) {
    .name = "Firestorm",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F8, 0xA301} },
    .mapping =
        "a:b9,b:b7,x:b8,y:b4,leftshoulder:b0,rightshoulder:b2,lefttrigger:b1,righttrigger:b3,"
        "start:b12,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
