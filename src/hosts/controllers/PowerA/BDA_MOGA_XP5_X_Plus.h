#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BDA_MOGA_XP5_X_Plus_24C6_891A) {
    .name = "BDA MOGA XP5-X Plus (24C6:891A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x891A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b12,start:b13,leftstick:b15,rightstick:b16,guide:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(BDA_MOGA_XP5_X_Plus_24C6_891B) {
    .name = "BDA MOGA XP5-X Plus (24C6:891B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x891B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
