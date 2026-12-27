#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_GameCube_Adapter) {
    .name = "DragonRise GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1846} },
    .mapping =
        "a:b4,b:b0,x:b8,y:b12,rightshoulder:b28,lefttrigger:a12,righttrigger:a16,"
        "start:b36,"
        "dpup:b48,dpdown:b56,dpleft:b60,dpright:b52,"
        "leftx:a0,lefty:a4,rightx:a20,righty:a8",
};
