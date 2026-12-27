#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Stick_mini_4_PS3) {
    .name = "Hori Fighting Stick mini 4 (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0088} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Fighting_Stick_mini_4_PS4) {
    .name = "Hori Fighting Stick mini 4 (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x0087} },
};
