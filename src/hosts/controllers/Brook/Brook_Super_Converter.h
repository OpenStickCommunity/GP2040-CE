#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Brook_Super_Converter) {
    .name = "Brook Super Converter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0C31} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
