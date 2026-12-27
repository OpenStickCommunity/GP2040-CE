#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Genesis_Mini_3B_Controller) {
    .name = "Sega Genesis Mini 3B Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0025} },
    .mapping =
        "a:b2,b:b1,righttrigger:b5,"
        "start:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};
