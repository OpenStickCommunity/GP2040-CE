#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Austgame_GameCube_Adapter) {
    .name = "Austgame GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x05E3, 0x0681} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,rightshoulder:b4,lefttrigger:+a4,righttrigger:-a4,"
        "start:b7,misc3:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
