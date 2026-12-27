#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rockfire_Space_Ranger) {
    .name = "Rockfire Space Ranger",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x3070} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b9,lefttrigger:b7,righttrigger:b8,"
        "back:b5,start:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
