#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Pro_3) {
    .name = "8BitDo Pro 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6009} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b17,paddle2:b16,paddle3:b2,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
