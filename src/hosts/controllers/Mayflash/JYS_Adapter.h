#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(JYS_Adapter_2F24_002D) {
    .name = "JYS Adapter (2F24:002D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x002D} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(JYS_Adapter_2F24_008A) {
    .name = "JYS Adapter (2F24:008A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x008A} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a2,righty:a3",
};
