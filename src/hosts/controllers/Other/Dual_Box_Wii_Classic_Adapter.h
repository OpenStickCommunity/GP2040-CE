#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Dual_Box_Wii_Classic_Adapter) {
    .name = "Dual Box Wii Classic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D79, 0x0301} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,guide:b10,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
