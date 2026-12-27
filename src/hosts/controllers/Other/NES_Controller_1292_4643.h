#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NES_Controller_1292_4643) {
    .name = "NES Controller (1292:4643)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4643} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
