#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Be1_GC101_Controller_1_03) {
    .name = "Be1 GC101 Controller 1.03",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C3, 0x9107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
