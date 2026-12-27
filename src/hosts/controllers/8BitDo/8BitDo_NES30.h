#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_NES30_1235_AB12) {
    .name = "8BitDo NES30 (1235:AB12)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB12} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_NES30_2DC8_AB12) {
    .name = "8BitDo NES30 (2DC8:AB12)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB12} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
