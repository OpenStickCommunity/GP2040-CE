#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NES_Adapter) {
    .name = "NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x464B} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
