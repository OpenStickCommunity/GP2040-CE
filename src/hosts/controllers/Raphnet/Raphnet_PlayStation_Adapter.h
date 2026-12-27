#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_PlayStation_Adapter) {
    .name = "Raphnet PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0044} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b5,start:b4,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
