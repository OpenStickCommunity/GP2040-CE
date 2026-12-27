#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RX_Gamepad) {
    .name = "RX Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00AD} },
    .mapping =
        "a:b0,b:b4,x:b2,y:b1,leftshoulder:b3,rightshoulder:b6,"
        "back:b11,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
