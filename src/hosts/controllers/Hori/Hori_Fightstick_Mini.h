#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fightstick_Mini) {
    .name = "Hori Fightstick Mini",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0137} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:a5,"
        "back:b6,start:b7,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
