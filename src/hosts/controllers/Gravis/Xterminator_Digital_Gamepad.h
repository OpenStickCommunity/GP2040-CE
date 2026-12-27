#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Xterminator_Digital_Gamepad) {
    .name = "Xterminator Digital Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:-a4,rightshoulder:b5,lefttrigger:+a4,righttrigger:b2,"
        "back:b10,start:b8,rightstick:b9,paddle1:b7,paddle2:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a5",
    .windowsAxes = true,
};
