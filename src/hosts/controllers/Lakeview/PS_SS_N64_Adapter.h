#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS_SS_N64_Adapter) {
    .name = "PS SS N64 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x1700} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b5,rightshoulder:b7,lefttrigger:b9,"
        "start:b8,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2~,righty:a3",
};
