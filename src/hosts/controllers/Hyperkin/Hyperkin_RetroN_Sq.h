#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_RetroN_Sq) {
    .name = "Hyperkin RetroN Sq",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x486A} },
    .mapping =
        "a:b3,b:b7,x:b2,y:b6,leftshoulder:b0,rightshoulder:b1,"
        "back:b5,start:b4,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
