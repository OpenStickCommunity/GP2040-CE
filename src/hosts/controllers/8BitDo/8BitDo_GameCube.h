#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_GameCube) {
    .name = "8BitDo GameCube",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x286A} },
    .mapping =
        "a:b0,b:b3,x:b1,y:b4,rightshoulder:b10,lefttrigger:a5,righttrigger:a4,"
        "start:b11,leftstick:b13,rightstick:b14,paddle1:b9,paddle2:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
