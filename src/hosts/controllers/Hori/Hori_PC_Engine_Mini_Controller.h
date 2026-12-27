#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_PC_Engine_Mini_Controller) {
    .name = "Hori PC Engine Mini Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0138} },
    .mapping =
        "a:b1,b:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
