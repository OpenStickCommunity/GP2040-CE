#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_T3_2_02) {
    .name = "GameSir T3 2.02",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x061A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
