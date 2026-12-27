#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Beitong_G3) {
    .name = "Beitong G3",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x5052} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b15,leftstick:b13,rightstick:b5,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
