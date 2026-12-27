#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tomee_SNES_Adapter) {
    .name = "Tomee SNES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D57, 0x0020} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};
