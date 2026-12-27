#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_P30_2DC8_5107) {
    .name = "8BitDo P30 (2DC8:5107)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_P30_2DC8_5108) {
    .name = "8BitDo P30 (2DC8:5108)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5108} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
