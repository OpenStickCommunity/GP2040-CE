#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ShanWan_Gamepad_2563_0527) {
    .name = "ShanWan Gamepad (2563:0527)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0527} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b9,lefttrigger:b7,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};
