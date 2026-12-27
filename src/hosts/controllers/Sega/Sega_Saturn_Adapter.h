#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Saturn_Adapter) {
    .name = "Sega Saturn Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0500, 0x9B28} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
