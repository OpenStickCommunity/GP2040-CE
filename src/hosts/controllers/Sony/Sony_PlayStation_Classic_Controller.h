#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PlayStation_Classic_Controller) {
    .name = "Sony PlayStation Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x054C, 0x0CDA} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
