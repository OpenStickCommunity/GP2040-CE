#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retro_Bit_Sega_Genesis_Adapter) {
    .name = "Retro Bit Sega Genesis Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4745} },
    .mapping =
        "a:b0,b:b2,x:b6,y:b8,rightshoulder:b10,lefttrigger:b14,righttrigger:b4,"
        "start:b12,"
        "dpup:-a2,dpdown:+a2,dpleft:-a0,dpright:+a0",
};
