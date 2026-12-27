#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Zero_2_2DC8_3230) {
    .name = "8BitDo Zero 2 (2DC8:3230)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3230} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a31",
};

HOST_CONTROLLER(8BitDo_Zero_2_2DC8_9018) {
    .name = "8BitDo Zero 2 (2DC8:9018)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9018} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
