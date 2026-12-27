#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Joystick) {
    .name = "Qanba Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1112} },
    .mapping =
        "a:b2,b:b0,x:b1,y:b3,leftshoulder:b5,rightshoulder:b7,lefttrigger:b4,righttrigger:b6,"
        "back:b10,start:b9,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};
