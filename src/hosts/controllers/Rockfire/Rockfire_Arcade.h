#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rockfire_Arcade) {
    .name = "Rockfire Arcade",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x6001} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b4,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
