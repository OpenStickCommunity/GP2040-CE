#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_ProPad) {
    .name = "InterAct ProPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x0253} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
