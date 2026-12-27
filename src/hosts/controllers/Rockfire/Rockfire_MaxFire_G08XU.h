#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rockfire_MaxFire_G08XU) {
    .name = "Rockfire MaxFire G08XU",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0xA000} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
