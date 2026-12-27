#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Alienware_Dual_Compatible_PlayStation_Controller) {
    .name = "Alienware Dual Compatible PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x187C, 0x0600} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
