#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(CoreOrbits_GamerPad) {
    .name = "CoreOrbits GamerPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D50, 0x619E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a4,righttrigger:a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b10,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
