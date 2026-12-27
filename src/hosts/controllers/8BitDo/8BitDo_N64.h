#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_N64_2DC8_2869) {
    .name = "8BitDo N64 (2DC8:2869)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2869} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "start:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N64_2DC8_3830) {
    .name = "8BitDo N64 (2DC8:3830)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3830}, {0x2DC8, 0x9002} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b10,"
        "start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b9,-rightx:b4,+righty:b3,-righty:b8",
    .windowsAxes = true,
};
