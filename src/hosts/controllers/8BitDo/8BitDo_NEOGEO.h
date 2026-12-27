#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_NEOGEO_2DC8_9025) {
    .name = "8BitDo NEOGEO (2DC8:9025)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9025} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_NEOGEO_2DC8_9026) {
    .name = "8BitDo NEOGEO (2DC8:9026)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9026} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
};
