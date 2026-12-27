#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_NES30_Pro_2002_9000) {
    .name = "8BitDo NES30 Pro (2002:9000)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2002, 0x9000}, {0x2DC8, 0x9001}, {0x3820, 0x0009} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_NES30_Pro_2DC8_3820) {
    .name = "8BitDo NES30 Pro (2DC8:3820)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3820} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
