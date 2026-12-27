#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RetroUSB_N64_RetroPort) {
    .name = "RetroUSB N64 RetroPort",
    .protocol = HostProtocol::HID,
    .ids = { {0x1234, 0x0004} },
    .mapping =
        "a:b7,b:b6,leftshoulder:b13,rightshoulder:b12,lefttrigger:b5,"
        "start:b4,"
        "dpup:b3,dpdown:b2,dpleft:b1,dpright:b0,"
        "leftx:a0,lefty:a1,+rightx:b8,-rightx:b9,+righty:b10,-righty:b11",
};
