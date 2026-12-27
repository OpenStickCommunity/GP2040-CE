#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_N64_Adapter) {
    .name = "Raphnet N64 Adapter",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x289B, 0x003C},
        {0x289B, 0x0061},
        {0x289B, 0x0063},
        {0x289B, 0x0064},
    },
    .mapping =
        "a:b0,b:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b2,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,+rightx:b9,-rightx:b8,+righty:b7,-righty:b6",
};
