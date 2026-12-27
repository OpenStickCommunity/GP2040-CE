#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NEXiLUX_GameCube_Adapter) {
    .name = "NEXiLUX GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1845} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};
