#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tomee_NES_Adapter) {
    .name = "Tomee NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D57, 0x0021} },
    .mapping =
        "a:b1,b:b0,"
        "back:b2,start:b3,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Tomee_SNES_Adapter) {
    .name = "Tomee SNES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D57, 0x0020} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Tomee_SNES_Controller) {
    .name = "Tomee SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD015} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
