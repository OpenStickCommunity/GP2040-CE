#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries_Nimbus) {
    .name = "SteelSeries Nimbus",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1420}, {0x1038, 0x1420} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "guide:b12,"
        "dpup:b8,dpdown:b9,dpleft:b11,dpright:b10,"
        "leftx:a0,lefty:a1~,rightx:a2,righty:a3~",
};
