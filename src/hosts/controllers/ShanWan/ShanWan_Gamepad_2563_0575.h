#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ShanWan_Gamepad_2563_0575) {
    .name = "ShanWan Gamepad (2563:0575)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0575} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
