#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retrolink_Sega_Saturn_Classic_Controller) {
    .name = "Retrolink Sega Saturn Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD013} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b5,rightshoulder:b2,lefttrigger:b6,righttrigger:b7,"
        "start:b8,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
