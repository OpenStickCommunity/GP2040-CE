#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_N30_Pro_2_2DC8_2865) {
    .name = "8BitDo N30 Pro 2 (2DC8:2865)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2865} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N30_Pro_2_2DC8_9015) {
    .name = "8BitDo N30 Pro 2 (2DC8:9015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9015} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a4,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
