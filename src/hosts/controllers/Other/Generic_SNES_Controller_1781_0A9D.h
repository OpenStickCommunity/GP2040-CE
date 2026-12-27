#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_SNES_Controller_1781_0A9D) {
    .name = "Generic SNES Controller (1781:0A9D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A9D}, {0x288B, 0x0003} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
