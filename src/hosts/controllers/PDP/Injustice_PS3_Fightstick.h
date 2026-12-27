#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Injustice_PS3_Fightstick) {
    .name = "Injustice PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0124} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
