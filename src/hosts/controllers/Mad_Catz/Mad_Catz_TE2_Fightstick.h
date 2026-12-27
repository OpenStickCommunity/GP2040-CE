#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_0738_3480) {
    .name = "Mad Catz TE2 Fightstick (0738:3480)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3480} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_0738_3481) {
    .name = "Mad Catz TE2 Fightstick (0738:3481)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3481} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b7,rightshoulder:b5,lefttrigger:b6,righttrigger:b4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_PS4) {
    .name = "Mad Catz TE2 Fightstick (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0738, 0x8480} },
};
