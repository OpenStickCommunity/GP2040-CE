#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3015) {
    .name = "8BitDo Ultimate C (2DC8:3015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3015} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3016) {
    .name = "8BitDo Ultimate C (2DC8:3016)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3016} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3017) {
    .name = "8BitDo Ultimate C (2DC8:3017)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3017} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_Xbox_360) {
    .name = "8BitDo Ultimate C (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2DC8, 0x2025} },
};
