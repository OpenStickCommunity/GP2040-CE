#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameStop) {
    .name = "GameStop",
    .protocol = HostProtocol::HID,
    .ids = { {0x5347, 0x6D61} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameStop_PS4_Fun_Controller) { "GameStop PS4 Fun Controller", HostProtocol::PS4, { {0x11C0, 0x4001} } };
HOST_CONTROLLER(GameStop_Xbox_360_Controller) { "GameStop Xbox 360 Controller", HostProtocol::Xbox360, { {0x0E6F, 0x0201} } };
