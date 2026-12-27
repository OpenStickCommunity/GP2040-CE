#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(HuiJia_GameCube_Adapter) {
    .name = "HuiJia GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0xF705} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};
