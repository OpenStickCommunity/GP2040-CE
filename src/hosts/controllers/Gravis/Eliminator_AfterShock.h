#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Eliminator_AfterShock) {
    .name = "Eliminator AfterShock",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4006} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,"
        "dpup:-a3,dpdown:+a3,dpleft:-a5,dpright:+a5,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a2",
};
