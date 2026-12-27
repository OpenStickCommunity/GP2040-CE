#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_S30) {
    .name = "8BitDo S30",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6728} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b8,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
