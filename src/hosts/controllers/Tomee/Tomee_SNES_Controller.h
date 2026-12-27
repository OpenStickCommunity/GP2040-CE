#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tomee_SNES_Controller) {
    .name = "Tomee SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD015} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
