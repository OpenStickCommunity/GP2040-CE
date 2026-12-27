#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Aquaplus_Piece) {
    .name = "Aquaplus Piece",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E19, 0x1001} },
    .mapping =
        "a:b1,b:b0,"
        "back:b3,start:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
