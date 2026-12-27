#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_USB_Controller_1A34_0823) {
    .name = "Generic USB Controller (1A34:0823)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0823} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
