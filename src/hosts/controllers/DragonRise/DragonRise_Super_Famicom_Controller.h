#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Super_Famicom_Controller) {
    .name = "DragonRise Super Famicom Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1804} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b33,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
