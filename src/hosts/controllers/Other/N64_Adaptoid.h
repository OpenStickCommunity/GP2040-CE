#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(N64_Adaptoid) {
    .name = "N64 Adaptoid",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F7, 0x0001} },
    .mapping =
        "a:b0,b:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b9,"
        "start:b8,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,+rightx:b2,-rightx:b4,+righty:b1,-righty:b5",
};
