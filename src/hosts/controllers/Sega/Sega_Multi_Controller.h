#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Multi_Controller) {
    .name = "Sega Multi Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0xE686} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:a2,rightshoulder:b5,lefttrigger:a3,righttrigger:b2,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
