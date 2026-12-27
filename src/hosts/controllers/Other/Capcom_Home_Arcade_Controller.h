#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Capcom_Home_Arcade_Controller) {
    .name = "Capcom Home Arcade Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C5A, 0x0024}, {0x1C5B, 0x0024}, {0x1C5B, 0x0025} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b2,rightshoulder:b5,"
        "back:b7,start:b6,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
