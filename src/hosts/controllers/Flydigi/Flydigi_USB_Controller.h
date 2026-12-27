#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_USB_Controller) {
    .name = "Flydigi USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0xC681} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
