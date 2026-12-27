#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(HitBox_Edition_Cthulhu) {
    .name = "HitBox Edition Cthulhu",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0x6208} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b12,guide:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
