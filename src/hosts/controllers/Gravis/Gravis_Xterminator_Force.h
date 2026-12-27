#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gravis_Xterminator_Force) {
    .name = "Gravis Xterminator Force",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4007} },
    .mapping =
        "a:a2,b:b2,x:b4,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b8,start:b9,leftstick:b0,guide:b3,"
        "leftx:a0,lefty:a1",
};
