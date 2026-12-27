#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Mega_Drive_Controller) {
    .name = "Generic Mega Drive Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x16C0, 0x0A99} },
    .mapping =
        "a:b0,b:b1,righttrigger:b2,"
        "start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
