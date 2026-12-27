#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_SideWinder_Plug_and_Play) {
    .name = "Microsoft SideWinder Plug and Play",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0027} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,lefttrigger:b4,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
