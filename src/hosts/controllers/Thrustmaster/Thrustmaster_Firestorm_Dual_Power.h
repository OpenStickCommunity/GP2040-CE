#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Power_044F_B300) {
    .name = "Thrustmaster Firestorm Dual Power (044F:B300)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB300} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b9,start:b10,leftstick:b11,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Power_044F_B304) {
    .name = "Thrustmaster Firestorm Dual Power (044F:B304)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB304} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
