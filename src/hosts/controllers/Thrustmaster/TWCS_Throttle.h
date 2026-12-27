#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(TWCS_Throttle) {
    .name = "TWCS Throttle",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB687} },
    .mapping =
        "lefttrigger:-a5,righttrigger:+a5,"
        "leftstick:b5,"
        "dpup:b6,dpdown:b8,dpleft:b9,dpright:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
