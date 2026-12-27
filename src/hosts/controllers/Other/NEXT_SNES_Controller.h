#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(NEXT_SNES_Controller) {
    .name = "NEXT SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0xE501} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,righttrigger:b6,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
