#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_Hammerhead) {
    .name = "InterAct Hammerhead",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x0239} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "start:b10,leftstick:b2,rightstick:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
