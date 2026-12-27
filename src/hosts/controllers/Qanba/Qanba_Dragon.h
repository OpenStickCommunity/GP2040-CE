#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Dragon_PS3) {
    .name = "Qanba Dragon (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2502} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Qanba_Dragon_PS4) {
    .name = "Qanba Dragon (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2500} },
};

HOST_CONTROLLER(Qanba_Dragon_Xbox_360) {
    .name = "Qanba Dragon (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2C22, 0x2503} },
};
