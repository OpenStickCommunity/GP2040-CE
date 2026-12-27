#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PlaySega) {
    .name = "PlaySega",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x0041} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "start:b8,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
