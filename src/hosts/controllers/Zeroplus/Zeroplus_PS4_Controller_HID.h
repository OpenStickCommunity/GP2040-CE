#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_PS4_Controller_HID) {
    .name = "Zeroplus PS4 Controller (HID)",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x0C12, 0x0708},
        {0x0C12, 0x0E18},
        {0x0C12, 0x0E1E},
        {0x0C12, 0x1CF2},
        {0x0C12, 0x1CF3},
        {0x0C12, 0x1CF4},
        {0x0C12, 0x1CF5},
        {0x0C12, 0x1E11},
        {0x0C12, 0x1E12},
        {0x0C12, 0x1E18},
        {0x0C12, 0x1E19},
        {0x0C12, 0x57A9},
        {0x0C12, 0x57AA},
    },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
