#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(XinMo_Dual_Arcade) {
    .name = "XinMo Dual Arcade",
    .protocol = HostProtocol::HID,
    .ids = { {0x16C0, 0x05E1} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,rightshoulder:b8,righttrigger:b10,"
        "back:b18,start:b16,"
        "dpup:-a2,dpdown:+a2,dpleft:-a0,dpright:+a0",
};
