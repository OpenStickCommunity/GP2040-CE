#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retro_Fighters_Brawler64_Pro) {
    .name = "Retro Fighters Brawler64 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E60, 0x1110}, {0x2560, 0x0570} },
    .mapping =
        "a:b2,b:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b10,-rightx:b0,+righty:b3,-righty:b11",
};
