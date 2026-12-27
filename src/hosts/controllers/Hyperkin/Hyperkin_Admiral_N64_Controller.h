#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Admiral_N64_Controller) {
    .name = "Hyperkin Admiral N64 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x200B} },
    .mapping =
        "a:b1,b:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b14,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b11,-rightx:b8,+righty:b13,-righty:b12",
    .windowsAxes = true,
};
