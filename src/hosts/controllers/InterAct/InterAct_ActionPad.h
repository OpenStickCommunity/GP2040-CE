#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_ActionPad) {
    .name = "InterAct ActionPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x3051} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
