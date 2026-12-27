#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_NES_Adapter) {
    .name = "Raphnet NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0002} },
    .mapping =
        "a:b7,b:b6,"
        "back:b5,start:b4,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
