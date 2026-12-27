#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_P301U_PlayStation_Adapter) {
    .name = "Elecom P301U PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2005} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
