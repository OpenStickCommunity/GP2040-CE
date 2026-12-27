#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_WingMan_Cordless) {
    .name = "Logitech WingMan Cordless",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC211} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b9,righttrigger:b10,"
        "back:b2,start:b8,guide:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
