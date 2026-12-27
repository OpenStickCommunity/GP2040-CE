#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Genius_Maxfire_Grandias_12) {
    .name = "Genius Maxfire Grandias 12",
    .protocol = HostProtocol::HID,
    .ids = { {0x1345, 0x1000} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
