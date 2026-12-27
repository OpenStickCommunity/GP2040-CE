#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_G7_Pro_HID) {
    .name = "GameSir G7 Pro (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1022} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G7_Pro_Xbox_One) {
    .name = "GameSir G7 Pro (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x3537, 0x109C} },
};
