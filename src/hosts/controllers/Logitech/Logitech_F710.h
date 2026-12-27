#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_F710_HID) {
    .name = "Logitech F710 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC219} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_F710_Xbox_360) {
    .name = "Logitech F710 (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x046D, 0xC21F} },
};
