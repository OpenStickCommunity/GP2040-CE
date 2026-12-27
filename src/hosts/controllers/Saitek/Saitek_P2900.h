#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_P2900) {
    .name = "Saitek P2900",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x040C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b12,leftstick:b10,rightstick:b11,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
