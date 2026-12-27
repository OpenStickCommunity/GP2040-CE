#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PlayStation_Portable) {
    .name = "Sony PlayStation Portable",
    .protocol = HostProtocol::HID,
    .ids = { {0x00FF, 0x01CB} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};
