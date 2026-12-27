#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Saturn_Adapter_2_0) {
    .name = "Raphnet Saturn Adapter 2.0",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0005} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
