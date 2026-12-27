#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_Sega_Saturn) {
    .name = "Flydigi Sega Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x010A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b5,start:b8,guide:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
