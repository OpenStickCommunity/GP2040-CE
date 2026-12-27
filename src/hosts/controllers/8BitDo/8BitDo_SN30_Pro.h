#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_2100) {
    .name = "8BitDo SN30 Pro (2DC8:2100)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2100} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_2101) {
    .name = "8BitDo SN30 Pro (2DC8:2101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2101} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_6001) {
    .name = "8BitDo SN30 Pro (2DC8:6001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6001} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_6101) {
    .name = "8BitDo SN30 Pro (2DC8:6101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6101} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
