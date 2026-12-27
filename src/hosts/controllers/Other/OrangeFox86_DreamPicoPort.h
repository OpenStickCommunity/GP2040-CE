#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(OrangeFox86_DreamPicoPort) {
    .name = "OrangeFox86 DreamPicoPort",
    .protocol = HostProtocol::HID,
    .ids = { {0x1209, 0x2F07} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,lefttrigger:a2,righttrigger:a5,"
        "start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
