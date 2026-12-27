#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Super_Famicom_Controller) {
    .name = "Generic Super Famicom Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x081F, 0xE401} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
