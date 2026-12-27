#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_P150) {
    .name = "Saitek P150",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0510} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b2,lefttrigger:b6,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
