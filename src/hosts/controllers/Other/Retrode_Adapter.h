#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retrode_Adapter) {
    .name = "Retrode Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0403, 0x97C1} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};
