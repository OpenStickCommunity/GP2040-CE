#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Joypad_Alpha_Shock) {
    .name = "Joypad Alpha Shock",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xC003} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
