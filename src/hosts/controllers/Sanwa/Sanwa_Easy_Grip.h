#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Easy_Grip) {
    .name = "Sanwa Easy Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5202} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
