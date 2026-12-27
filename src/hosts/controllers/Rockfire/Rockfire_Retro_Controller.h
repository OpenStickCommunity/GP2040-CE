#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rockfire_Retro_Controller) {
    .name = "Rockfire Retro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2060} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
