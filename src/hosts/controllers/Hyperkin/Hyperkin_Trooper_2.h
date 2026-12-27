#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Trooper_2) {
    .name = "Hyperkin Trooper 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x386A} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b2,rightshoulder:b3,"
        "back:b4,start:b5,"
        "leftx:a0,lefty:a1",
};
