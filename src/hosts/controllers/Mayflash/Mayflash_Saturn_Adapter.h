#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Saturn_Adapter) {
    .name = "Mayflash Saturn Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3010} },
    .mapping =
        "a:b0,b:b2,x:b6,y:b8,leftshoulder:b10,rightshoulder:b12,lefttrigger:b14,righttrigger:b4,"
        "start:b18,"
        "dpup:b24,dpdown:b28,dpleft:b30,dpright:b26",
};
