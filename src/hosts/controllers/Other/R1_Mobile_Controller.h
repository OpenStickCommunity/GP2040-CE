#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(R1_Mobile_Controller) {
    .name = "R1 Mobile Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x248A, 0x8266} },
    .mapping =
        "a:b3,b:b1,x:b4,y:b0,"
        "back:b7,start:b6,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
