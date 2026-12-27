#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_WingMan_RumblePad) {
    .name = "Logitech WingMan RumblePad",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC20A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
