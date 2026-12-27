#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_SNES_Controller_1292_5346) {
    .name = "Generic SNES Controller (1292:5346)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x5346} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
