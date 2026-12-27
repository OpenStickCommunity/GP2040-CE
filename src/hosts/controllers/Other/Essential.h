#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Essential) {
    .name = "Essential",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C10, 0x1C18} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a0,rightx:a3,righty:a2",
    .windowsAxes = true,
};
