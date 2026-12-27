#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_JC_U909Z) {
    .name = "Elecom JC-U909Z",
    .protocol = HostProtocol::HID,
    .ids = { {0x0012, 0x00E5} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b2,lefttrigger:b6,righttrigger:b5,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
