#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Scout_Premium_SNES_Controller) {
    .name = "Hyperkin Scout Premium SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x200A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
