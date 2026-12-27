#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nyko_Airflo_EX) {
    .name = "Nyko Airflo EX",
    .protocol = HostProtocol::HID,
    .ids = { {0x124B, 0x4D01} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b11,rightstick:b12,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
