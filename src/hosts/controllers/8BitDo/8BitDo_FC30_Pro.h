#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_FC30_Pro_2DC8_3810) {
    .name = "8BitDo FC30 Pro (2DC8:3810)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3810} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_FC30_Pro_2DC8_9000) {
    .name = "8BitDo FC30 Pro (2DC8:9000)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a4,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
