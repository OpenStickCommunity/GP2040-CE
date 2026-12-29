#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(EasySMX) {
    .name = "EasySMX",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C1, 0x9101} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(EasySMX_Controller) {
    .name = "EasySMX Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x9100} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(EasySMX_ESM_9101) { "EasySMX ESM-9101", HostProtocol::XboxOne, { {0x2F24, 0x0091} } };
