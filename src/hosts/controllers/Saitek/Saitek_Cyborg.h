#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_Cyborg_06A3_F51A) {
    .name = "Saitek Cyborg (06A3:F51A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF51A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:-a2,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Saitek_Cyborg_06A3_F623) {
    .name = "Saitek Cyborg (06A3:F623)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF623} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
};
