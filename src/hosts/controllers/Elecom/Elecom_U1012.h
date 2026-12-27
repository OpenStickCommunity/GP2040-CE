#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_U1012) {
    .name = "Elecom U1012",
    .protocol = HostProtocol::HID,
    .ids = { {0x1241, 0x5044} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
