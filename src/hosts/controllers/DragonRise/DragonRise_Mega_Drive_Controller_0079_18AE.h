#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Mega_Drive_Controller_0079_18AE) {
    .name = "DragonRise Mega Drive Controller (0079:18AE)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x18AE} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,rightshoulder:b6,righttrigger:b2,"
        "back:b7,start:b9,"
        "dpup:b2,dpdown:b14,dpleft:b15,dpright:b13",
    .windowsAxes = true,
};
