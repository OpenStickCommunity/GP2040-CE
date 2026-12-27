#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries_Stratus_Duo_HID) {
    .name = "SteelSeries Stratus Duo (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1431} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(SteelSeries_Stratus_Duo_Xbox_360) {
    .name = "SteelSeries Stratus Duo (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1038, 0x1430}, {0x1038, 0x1431} },
};
