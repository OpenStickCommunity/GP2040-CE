#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Joystick_Q4RAF) {
    .name = "Qanba Joystick Q4RAF",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0401} },
    .mapping =
        "a:b5,b:b6,x:b1,y:b2,leftshoulder:b0,rightshoulder:b3,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
