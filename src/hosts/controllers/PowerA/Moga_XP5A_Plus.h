#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Moga_XP5A_Plus_24C6_892A) {
    .name = "Moga XP5A Plus (24C6:892A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x892A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b21,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Moga_XP5A_Plus_24C6_892B) {
    .name = "Moga XP5A Plus (24C6:892B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x892B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
