#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries_Stratus_XL_0111_1417) {
    .name = "SteelSeries Stratus XL (0111:1417)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1417} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "start:b12,"
        "dpup:b8,dpdown:b9,dpleft:b11,dpright:b10,"
        "leftx:a0,lefty:a1~,rightx:a2,righty:a3~",
};

HOST_CONTROLLER(SteelSeries_Stratus_XL_1038_1418) {
    .name = "SteelSeries Stratus XL (1038:1418)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1038, 0x1418} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b18,start:b9,leftstick:b10,rightstick:b11,guide:b19,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
