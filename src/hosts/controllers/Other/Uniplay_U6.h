#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Uniplay_U6) {
    .name = "Uniplay U6",
    .protocol = HostProtocol::HID,
    .ids = { {0x1915, 0x7856} },
    .mapping =
        "a:b3,b:b6,x:b11,y:b13,leftshoulder:b17,rightshoulder:b19,lefttrigger:b21,righttrigger:b23,"
        "back:b25,start:b27,leftstick:b31,rightstick:b33,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a3,rightx:a4,righty:a5",
};
