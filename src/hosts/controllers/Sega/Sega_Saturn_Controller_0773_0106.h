#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Saturn_Controller_0773_0106) {
    .name = "Sega Saturn Controller (0773:0106)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0773, 0x0106} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
