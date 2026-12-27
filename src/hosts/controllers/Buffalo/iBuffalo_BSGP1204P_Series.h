#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(iBuffalo_BSGP1204P_Series) {
    .name = "iBuffalo BSGP1204P Series",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x0010} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
