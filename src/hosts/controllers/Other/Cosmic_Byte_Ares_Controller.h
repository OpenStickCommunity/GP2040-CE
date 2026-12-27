#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cosmic_Byte_Ares_Controller) {
    .name = "Cosmic Byte Ares Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x057A} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
