#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_SNES_Controller_1781_0A96) {
    .name = "Generic SNES Controller (1781:0A96)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A96} },
    .mapping =
        "a:b4,b:b0,x:b5,y:b1,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
