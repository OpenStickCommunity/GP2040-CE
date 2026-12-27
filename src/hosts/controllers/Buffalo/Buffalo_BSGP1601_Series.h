#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Buffalo_BSGP1601_Series) {
    .name = "Buffalo BSGP1601 Series",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x000B} },
    .mapping =
        "a:b5,b:b3,x:b4,y:b2,leftshoulder:b8,rightshoulder:b9,lefttrigger:b6,righttrigger:b7,"
        "back:b12,start:b13,leftstick:b10,rightstick:b11,guide:b15,misc1:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
