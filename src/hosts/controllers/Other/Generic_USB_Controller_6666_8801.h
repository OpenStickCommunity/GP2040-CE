#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_USB_Controller_6666_8801) {
    .name = "Generic USB Controller (6666:8801)",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x8801} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
