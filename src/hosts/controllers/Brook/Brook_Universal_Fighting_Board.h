#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Brook_Universal_Fighting_Board) {
    .name = "Brook Universal Fighting Board",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0EF7} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
