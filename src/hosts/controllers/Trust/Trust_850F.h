#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Trust_850F) {
    .name = "Trust 850F",
    .protocol = HostProtocol::HID,
    .ids = { {0x06D6, 0x002A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
