#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_GameCube_Adapter_289B_0062) {
    .name = "Raphnet GameCube Adapter (289B:0062)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0062} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_GameCube_Adapter_289B_0065) {
    .name = "Raphnet GameCube Adapter (289B:0065)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0065} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
