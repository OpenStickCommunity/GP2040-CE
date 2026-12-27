#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Belkin_Nostromo_N40) {
    .name = "Belkin Nostromo N40",
    .protocol = HostProtocol::HID,
    .ids = { {0x050D, 0x0802} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
