#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D003) {
    .name = "Thrustmaster Run N Drive (044F:D003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD003} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:-a3,righttrigger:-a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,paddle1:b6,paddle2:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D008) {
    .name = "Thrustmaster Run N Drive (044F:D008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D009) {
    .name = "Thrustmaster Run N Drive (044F:D009)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD009} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
