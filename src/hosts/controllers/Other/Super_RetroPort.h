#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Super_RetroPort) {
    .name = "Super RetroPort",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x00F1} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b5,rightshoulder:b7,"
        "back:b4,start:b6,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
