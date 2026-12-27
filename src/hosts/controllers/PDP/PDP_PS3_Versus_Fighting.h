#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_PS3_Versus_Fighting) {
    .name = "PDP PS3 Versus Fighting",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0109} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
