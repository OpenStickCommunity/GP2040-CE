#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(IMS_PCU0) {
    .name = "IMS PCU0",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0x0082} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,"
        "back:b4,start:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
