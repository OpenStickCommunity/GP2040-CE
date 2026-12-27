#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Technosaurus_Magic_Gamepad) {
    .name = "Technosaurus Magic Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x00E0, 0x410E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:+a2,righttrigger:+a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
