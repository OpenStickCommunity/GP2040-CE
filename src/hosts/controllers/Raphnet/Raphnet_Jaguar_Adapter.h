#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Jaguar_Adapter) {
    .name = "Raphnet Jaguar Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0018} },
    .mapping =
        "a:b2,b:b1,x:b11,y:b12,leftshoulder:b13,rightshoulder:b0,lefttrigger:b8,righttrigger:b10,"
        "back:b4,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
