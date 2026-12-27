#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Havit_HV_G60) {
    .name = "Havit HV G60",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0xE101} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
