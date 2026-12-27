#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Akishop_Customs_PS360_Fightstick) {
    .name = "Akishop Customs PS360 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0010, 0x0082} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b12,start:b9,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
