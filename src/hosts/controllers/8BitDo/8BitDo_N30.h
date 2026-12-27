#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_N30_2DC8_02E0) {
    .name = "8BitDo N30 (2DC8:02E0)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x02E0} },
    .mapping =
        "a:b0,b:b1,"
        "back:b7,start:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_N30_2DC8_1003) {
    .name = "8BitDo N30 (2DC8:1003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x1003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b9,lefttrigger:b6,righttrigger:b8,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(8BitDo_N30_2DC8_1080) {
    .name = "8BitDo N30 (2DC8:1080)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x1080} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_N30_2DC8_2820) {
    .name = "8BitDo N30 (2DC8:2820)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2820} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_N30_2DC8_5104) {
    .name = "8BitDo N30 (2DC8:5104)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5104} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
