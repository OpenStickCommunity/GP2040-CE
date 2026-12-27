#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Dogbone) {
    .name = "8BitDo Dogbone",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5109} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
