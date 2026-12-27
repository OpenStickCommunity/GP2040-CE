#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_4Button) {
    .name = "Sanwa 4Button",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD110} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
