#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Analog_2) {
    .name = "Thrustmaster Firestorm Dual Analog 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB303} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b8,righttrigger:b9,"
        "leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
