#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PS3_Controller) {
    .name = "Sony PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x8888, 0x0308} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
