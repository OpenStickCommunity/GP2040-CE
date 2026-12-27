#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_GameCube_Controller) {
    .name = "DragonRise GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1847} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
