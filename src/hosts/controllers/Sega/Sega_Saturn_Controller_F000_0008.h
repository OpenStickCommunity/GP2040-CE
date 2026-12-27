#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Saturn_Controller_F000_0008) {
    .name = "Sega Saturn Controller (F000:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x0008} },
    .mapping =
        "a:b1,b:b2,x:b5,y:b6,rightshoulder:b7,righttrigger:b3,"
        "start:b0,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
