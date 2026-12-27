#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nyko_Playpad) {
    .name = "Nyko Playpad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D79, 0x0009} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
