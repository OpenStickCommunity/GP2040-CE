#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Magic_NS_0079_18D2) {
    .name = "Mayflash Magic NS (0079:18D2)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x18D2} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Magic_NS_20D6_A710) {
    .name = "Mayflash Magic NS (20D6:A710)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA710} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Magic_NS_2F24_0073) {
    .name = "Mayflash Magic NS (2F24:0073)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x0073} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a2,righty:a3",
};
