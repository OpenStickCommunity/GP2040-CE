#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_VLX_0F0D_006F) {
    .name = "Hori Real Arcade Pro 4 VLX (0F0D:006F)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x006F} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_VLX_0F0D_0070) {
    .name = "Hori Real Arcade Pro 4 VLX (0F0D:0070)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0070} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
