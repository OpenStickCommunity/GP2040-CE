#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_GameCube_Adapter) {
    .name = "Mayflash GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1843} },
    .mapping =
        "a:b4,b:b0,x:b8,y:b12,rightshoulder:b28,lefttrigger:a12,righttrigger:a16,"
        "start:b36,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a20,righty:a8",
};
