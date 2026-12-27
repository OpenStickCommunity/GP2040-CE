#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SFX) {
    .name = "SFX",
    .protocol = HostProtocol::HID,
    .ids = { {0x073B, 0xA104} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b6,rightshoulder:b9,lefttrigger:b4,righttrigger:b5,"
        "back:b7,start:b8,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
