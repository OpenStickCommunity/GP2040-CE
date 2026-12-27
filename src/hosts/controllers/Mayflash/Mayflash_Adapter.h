#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Adapter) {
    .name = "Mayflash Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3013} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,leftshoulder:b12,rightshoulder:b14,lefttrigger:b16,"
        "back:b16,start:b18,"
        "dpup:h0.4,dpdown:h0.8,dpleft:h0.2,dpright:h0.1,"
        "leftx:a0,lefty:a2,rightx:a6~,righty:a4",
};
