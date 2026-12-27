#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_2C_2DC8_301B) {
    .name = "8BitDo Ultimate 2C (2DC8:301B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x301B}, {0x2DC8, 0x301D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b5,paddle2:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2C_2DC8_301C) {
    .name = "8BitDo Ultimate 2C (2DC8:301C)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x301C} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Ultimate_2C_Xbox_One) {
    .name = "8BitDo Ultimate 2C (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2DC8, 0x310A} },
};
