#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Pokken_Tournament_DX_Pro) {
    .name = "Hori Pokken Tournament DX Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0092} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
