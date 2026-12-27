#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Dual_Strike) {
    .name = "Microsoft Dual Strike",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0028} },
    .mapping =
        "a:b3,b:b2,x:b1,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,"
        "back:b4,start:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a0,righty:a1~",
};
