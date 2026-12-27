#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_SideWinder_Freestyle_Pro) {
    .name = "Microsoft SideWinder Freestyle Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x000E} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "back:b9,start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
