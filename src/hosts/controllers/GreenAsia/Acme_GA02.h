#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Acme_GA02) {
    .name = "Acme GA02",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x0012} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
