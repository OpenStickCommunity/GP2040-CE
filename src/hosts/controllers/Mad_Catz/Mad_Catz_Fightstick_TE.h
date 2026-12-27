#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Fightstick_TE) {
    .name = "Mad Catz Fightstick TE",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0xB738} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b8,righttrigger:b9,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
