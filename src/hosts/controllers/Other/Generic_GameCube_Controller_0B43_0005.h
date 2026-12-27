#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_GameCube_Controller_0B43_0005) {
    .name = "Generic GameCube Controller (0B43:0005)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B43, 0x0005} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,rightshoulder:b6,lefttrigger:a4,righttrigger:a3,"
        "start:b7,"
        "dpup:b11,dpdown:b10,dpleft:b8,dpright:b9,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
