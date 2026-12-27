#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Belkin_Nostromo_N45) {
    .name = "Belkin Nostromo N45",
    .protocol = HostProtocol::HID,
    .ids = { {0x050D, 0x0803} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b10,leftstick:b12,rightstick:b11,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
