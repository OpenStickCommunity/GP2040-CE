#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Arcade_TES_PS3_Fightstick) {
    .name = "Mad Catz Arcade TES PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3285} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
