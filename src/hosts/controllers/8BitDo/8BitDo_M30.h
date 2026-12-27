#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_M30_0CA3_0024) {
    .name = "8BitDo M30 (0CA3:0024)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0024} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b4,lefttrigger:b5,righttrigger:b7,"
        "start:b8,guide:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_0651) {
    .name = "8BitDo M30 (2DC8:0651)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x0651} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,guide:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5001) {
    .name = "8BitDo M30 (2DC8:5001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5001} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,rightshoulder:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5006) {
    .name = "8BitDo M30 (2DC8:5006)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5006} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b8,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b11,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5101) {
    .name = "8BitDo M30 (2DC8:5101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5101} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,rightshoulder:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_M30_Xbox_One) {
    .name = "8BitDo M30 (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2DC8, 0x200A} },
};
