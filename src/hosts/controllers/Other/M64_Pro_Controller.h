#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(M64_Pro_Controller) {
    .name = "M64 Pro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x374E, 0x0111} },
    .mapping =
        "a:b0,x:b1,leftshoulder:b3,rightshoulder:b4,lefttrigger:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b8,-rightx:b7,+righty:b6,-righty:b5",
};
