#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_GC_and_N64_Adapter_1740_057F) {
    .name = "Raphnet GC and N64 Adapter (1740:057F)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1740, 0x057F} },
    .mapping =
        "a:b5,b:b3,x:b4,y:b2,leftshoulder:b6,rightshoulder:b7,lefttrigger:-a4,righttrigger:-a5,"
        "back:b8,start:b1,"
        "dpup:b9,dpdown:b10,dpleft:b12,dpright:b11,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Raphnet_GC_and_N64_Adapter_289B_0032) {
    .name = "Raphnet GC and N64 Adapter (289B:0032)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0032}, {0x289B, 0x0060} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
