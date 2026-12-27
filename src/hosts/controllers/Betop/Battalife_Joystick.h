#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Battalife_Joystick) {
    .name = "Battalife Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5213} },
    .mapping =
        "a:b6,b:b7,x:b4,y:b5,leftshoulder:b0,rightshoulder:b1,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
