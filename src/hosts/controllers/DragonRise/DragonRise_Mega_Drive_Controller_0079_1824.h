#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Mega_Drive_Controller_0079_1824) {
    .name = "DragonRise Mega Drive Controller (0079:1824)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1824} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
