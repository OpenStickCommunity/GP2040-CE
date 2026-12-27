#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Revolution_X_Unlimited) {
    .name = "Nacon Revolution X Unlimited",
    .protocol = HostProtocol::HID,
    .ids = { {0x3285, 0x0689} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
