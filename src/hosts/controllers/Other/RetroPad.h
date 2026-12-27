#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RetroPad) {
    .name = "RetroPad",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x0003} },
    .mapping =
        "a:b1,b:b5,x:b0,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
};
