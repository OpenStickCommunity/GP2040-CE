#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Miku_Project_Diva_X_HD_0F0D_00A5) {
    .name = "Hori Miku Project Diva X HD (0F0D:00A5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00A5} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Miku_Project_Diva_X_HD_0F0D_00A6) {
    .name = "Hori Miku Project Diva X HD (0F0D:00A6)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00A6} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
