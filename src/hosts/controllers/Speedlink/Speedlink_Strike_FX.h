#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Speedlink_Strike_FX_0E8F_0008) {
    .name = "Speedlink Strike FX (0E8F:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x0008} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Speedlink_Strike_FX_0E8F_3075) {
    .name = "Speedlink Strike FX (0E8F:3075)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3075} },
    .mapping =
        "b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b1,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
