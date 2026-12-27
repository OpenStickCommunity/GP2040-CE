#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Joytech_JS_112) {
    .name = "Joytech JS-112",
    .protocol = HostProtocol::HID,
    .ids = { {0x018B, 0x0123} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a2,lefty:a3,rightx:a0,righty:a1",
    .windowsAxes = true,
};
