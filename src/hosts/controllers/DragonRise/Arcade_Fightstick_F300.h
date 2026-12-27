#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Arcade_Fightstick_F300) {
    .name = "Arcade Fightstick F300",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1830} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};
