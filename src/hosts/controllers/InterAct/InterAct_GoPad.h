#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_GoPad) {
    .name = "InterAct GoPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x3000} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "leftx:a0,lefty:a1",
};
