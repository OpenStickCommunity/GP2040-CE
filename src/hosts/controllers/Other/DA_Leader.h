#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DA_Leader) {
    .name = "DA Leader",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F8, 0xA300} },
    .mapping =
        "a:b7,b:b6,x:b4,y:b5,leftshoulder:b0,rightshoulder:b2,lefttrigger:b1,righttrigger:b3,"
        "back:b10,start:b12,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
