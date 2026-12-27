#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Dual_NES_Adapter) {
    .name = "Raphnet Dual NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0042} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
