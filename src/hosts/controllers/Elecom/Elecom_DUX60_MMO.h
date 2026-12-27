#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_DUX60_MMO) {
    .name = "Elecom DUX60 MMO",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x200A} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b8,rightshoulder:b11,lefttrigger:b12,righttrigger:b13,"
        "back:b17,start:b20,leftstick:b14,rightstick:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
