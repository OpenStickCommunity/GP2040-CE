#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(THEGamepad) {
    .name = "THEGamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C59, 0x0026} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};
