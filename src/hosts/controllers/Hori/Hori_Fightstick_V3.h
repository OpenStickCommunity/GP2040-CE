#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fightstick_V3_0F0D_0021) {
    .name = "Hori Fightstick V3 (0F0D:0021)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0021} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fightstick_V3_0F0D_0027) {
    .name = "Hori Fightstick V3 (0F0D:0027)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0027} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
