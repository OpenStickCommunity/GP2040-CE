#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Dreamcast_Adapter_289B_0008) {
    .name = "Raphnet Dreamcast Adapter (289B:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0008} },
    .mapping =
        "a:b2,b:b1,x:b10,y:b9,lefttrigger:a2,righttrigger:a3,"
        "start:b3,"
        "dpup:b4,dpdown:b5,dpleft:b6,dpright:b7,"
        "leftx:a0,righty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Dreamcast_Adapter_289B_00D0) {
    .name = "Raphnet Dreamcast Adapter (289B:00D0)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x00D0} },
    .mapping =
        "a:b1,b:b0,x:b5,y:b4,lefttrigger:+a5,righttrigger:+a2,"
        "start:b3,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
