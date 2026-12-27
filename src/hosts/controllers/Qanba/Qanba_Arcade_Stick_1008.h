#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Arcade_Stick_1008) {
    .name = "Qanba Arcade Stick 1008",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1100} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
