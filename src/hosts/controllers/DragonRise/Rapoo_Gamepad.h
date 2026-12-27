#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rapoo_Gamepad) {
    .name = "Rapoo Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x188F} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
