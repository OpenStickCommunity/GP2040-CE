#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mobapad_Chitu_HD_1949_0409) {
    .name = "Mobapad Chitu HD (1949:0409)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1949, 0x0409} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mobapad_Chitu_HD_2345_E015) {
    .name = "Mobapad Chitu HD (2345:E015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2345, 0xE015} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
