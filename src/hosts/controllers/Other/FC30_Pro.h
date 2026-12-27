#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(FC30_Pro) {
    .name = "FC30 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x1002, 0x9000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
