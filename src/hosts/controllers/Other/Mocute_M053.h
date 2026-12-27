#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mocute_M053) {
    .name = "Mocute M053",
    .protocol = HostProtocol::HID,
    .ids = { {0xFFFF, 0x0000} },
    .mapping =
        "a:b3,b:b2,x:b1,y:b0,leftshoulder:b11,rightshoulder:b10,lefttrigger:b5,righttrigger:b4,"
        "back:b9,start:b8,leftstick:b7,rightstick:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
