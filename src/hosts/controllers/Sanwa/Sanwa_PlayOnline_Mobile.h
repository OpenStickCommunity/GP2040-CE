#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_PlayOnline_Mobile) {
    .name = "Sanwa PlayOnline Mobile",
    .protocol = HostProtocol::HID,
    .ids = { {0x0773, 0x0104} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
