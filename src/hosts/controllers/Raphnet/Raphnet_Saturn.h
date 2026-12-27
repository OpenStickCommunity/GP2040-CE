#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Saturn) {
    .name = "Raphnet Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0043} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "start:b8,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
