#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_GameCube_Controller) {
    .name = "Mayflash GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1844} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};
