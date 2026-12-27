#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Sega_Saturn) {
    .name = "Generic Sega Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x057E} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,leftshoulder:b8,rightshoulder:b9,lefttrigger:a5,righttrigger:a4,"
        "start:b13,"
        "dpup:b17,dpdown:b16,dpleft:b15,dpright:b14,"
        "leftx:a0,lefty:a2",
};
