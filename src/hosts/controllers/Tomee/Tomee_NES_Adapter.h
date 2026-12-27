#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tomee_NES_Adapter) {
    .name = "Tomee NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D57, 0x0021} },
    .mapping =
        "a:b1,b:b0,"
        "back:b2,start:b3,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};
