#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Unico_MVS_Mini_Pad) {
    .name = "Unico MVS Mini Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x1112} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
