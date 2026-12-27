#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NeoGeo_X_Arcade_Stick) {
    .name = "NeoGeo X Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4E47} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
