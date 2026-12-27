#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retronic_Adapter) {
    .name = "Retronic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A99} },
    .mapping =
        "a:b0,"
        "leftx:a0,lefty:a1",
};
