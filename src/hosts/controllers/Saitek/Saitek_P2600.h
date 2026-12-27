#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_P2600_06A3_5F0D) {
    .name = "Saitek P2600 (06A3:5F0D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x5F0D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P2600_06A3_FF0D) {
    .name = "Saitek P2600 (06A3:FF0D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xFF0D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
