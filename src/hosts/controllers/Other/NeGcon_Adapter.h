#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NeGcon_Adapter) {
    .name = "NeGcon Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x03EB, 0x0000} },
    .mapping =
        "a:a2,b:b13,x:a3,y:b12,lefttrigger:a4,righttrigger:b11,"
        "start:b3,"
        "dpup:b4,dpdown:b6,dpleft:b7,dpright:b5,"
        "leftx:a1",
    .windowsAxes = true,
};
