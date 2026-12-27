#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_P220) {
    .name = "Saitek P220",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0107} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b6,rightshoulder:b4,lefttrigger:b7,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
