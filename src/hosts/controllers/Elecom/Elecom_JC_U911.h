#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_JC_U911) {
    .name = "Elecom JC-U911",
    .protocol = HostProtocol::HID,
    .ids = { {0x0012, 0x5010} },
    .mapping =
        "a:b1,b:b2,x:b4,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b3,start:b0,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
