#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_2_HID) {
    .name = "8BitDo Ultimate 2 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b17,paddle2:b16,paddle3:b2,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2_Xbox_360) {
    .name = "8BitDo Ultimate 2 (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2DC8, 0x310B} },
};
