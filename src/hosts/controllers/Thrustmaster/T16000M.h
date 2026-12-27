#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(T16000M) {
    .name = "T16000M",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB10A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "back:b12,start:b10,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
