#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_SNES_Controller_0314_1809) {
    .name = "Generic SNES Controller (0314:1809)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0314, 0x1809} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
