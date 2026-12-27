#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Retro_Controller) {
    .name = "DragonRise Retro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0011} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};
