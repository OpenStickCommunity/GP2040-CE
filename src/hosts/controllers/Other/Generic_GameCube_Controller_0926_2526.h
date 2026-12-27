#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_GameCube_Controller_0926_2526) {
    .name = "Generic GameCube Controller (0926:2526)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0926, 0x2526} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,lefttrigger:a4,righttrigger:a5,"
        "start:b7,guide:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
