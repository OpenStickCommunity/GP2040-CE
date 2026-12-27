#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Wii_Classic_Adapter_289B_002B) {
    .name = "Raphnet Wii Classic Adapter (289B:002B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x002B}, {0x289B, 0x002C} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b3,guide:b10,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Wii_Classic_Adapter_289B_0080) {
    .name = "Raphnet Wii Classic Adapter (289B:0080)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0080} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b3,guide:b10,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
