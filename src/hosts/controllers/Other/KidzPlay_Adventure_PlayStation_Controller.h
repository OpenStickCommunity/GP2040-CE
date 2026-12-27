#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(KidzPlay_Adventure_PlayStation_Controller) {
    .name = "KidzPlay Adventure PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0xACC4, 0x801C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
