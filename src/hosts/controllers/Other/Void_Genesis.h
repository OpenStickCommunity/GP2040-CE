#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Void_Genesis) {
    .name = "Void Genesis",
    .protocol = HostProtocol::HID,
    .ids = { {0x38D2, 0x1010}, {0x38D2, 0x1012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b2,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b16,start:b19,leftstick:b9,rightstick:b10,guide:b6,misc1:b18,misc2:b21,misc3:b20,paddle1:b22,paddle2:b15,paddle3:b23,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
