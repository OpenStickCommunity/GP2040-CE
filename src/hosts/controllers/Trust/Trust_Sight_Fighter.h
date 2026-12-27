#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Trust_Sight_Fighter) {
    .name = "Trust Sight Fighter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0458, 0x100A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b5,start:b2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
