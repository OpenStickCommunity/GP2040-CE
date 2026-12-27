#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Techmobility_Impact) {
    .name = "Techmobility Impact",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0315} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
