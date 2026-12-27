#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_G3w_05AC_055B) {
    .name = "GameSir G3w (05AC:055B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x055B} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G3w_20BC_5500) {
    .name = "GameSir G3w (20BC:5500)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x5500} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
