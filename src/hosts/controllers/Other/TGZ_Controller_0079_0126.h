#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(TGZ_Controller_0079_0126) {
    .name = "TGZ Controller (0079:0126)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0126} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
