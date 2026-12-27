#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_SN30_2DC8_2840) {
    .name = "8BitDo SN30 (2DC8:2840)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2840}, {0x2DC8, 0x9012} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_2862) {
    .name = "8BitDo SN30 (2DC8:2862)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2862}, {0x2DC8, 0x3000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_5103) {
    .name = "8BitDo SN30 (2DC8:5103)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5103} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_AB20) {
    .name = "8BitDo SN30 (2DC8:AB20)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB20} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
