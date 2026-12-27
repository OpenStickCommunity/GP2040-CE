#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Xiaomi_Black_Shark_L) {
    .name = "Xiaomi Black Shark (L)",
    .protocol = HostProtocol::HID,
    .ids = { {0xFFE0, 0x0102} },
    .mapping =
        "leftshoulder:b5,lefttrigger:b7,"
        "back:b0,"
        "dpup:b8,dpdown:b11,dpleft:b9,dpright:b10,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
