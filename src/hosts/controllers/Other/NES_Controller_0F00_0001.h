#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NES_Controller_0F00_0001) {
    .name = "NES Controller (0F00:0001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F00, 0x0001} },
    .mapping =
        "a:b1,b:b0,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
