#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Trust_Predator_GM1200) {
    .name = "Trust Predator GM1200",
    .protocol = HostProtocol::HID,
    .ids = { {0x145F, 0x012A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
