#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Smart_Grip_II) {
    .name = "Sanwa Smart Grip II",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2061} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
