#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(iGUGU_Gamecore) {
    .name = "iGUGU Gamecore",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D51, 0x3002} },
    .mapping =
        "leftshoulder:b1,rightshoulder:b0,lefttrigger:b3,righttrigger:b2,"
        "leftstick:b4,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
