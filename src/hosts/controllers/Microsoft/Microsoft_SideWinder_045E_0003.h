#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_SideWinder_045E_0003) {
    .name = "Microsoft SideWinder (045E:0003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b9,start:b8,"
        "leftx:a0,lefty:a1",
};
