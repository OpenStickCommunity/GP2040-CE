#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(THEC64_Joystick) {
    .name = "THEC64 Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C59, 0x0024} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a4",
};
