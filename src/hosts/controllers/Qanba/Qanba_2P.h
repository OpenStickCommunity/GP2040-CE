#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_2P) {
    .name = "Qanba 2P",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1102} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
