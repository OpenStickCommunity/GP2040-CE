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

HOST_CONTROLLER(Retro_Fighters_D6_0079_0016) {
    .name = "Retro Fighters D6 (0079:0016)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0016} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,misc1:b10,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Retro_Fighters_D6_2563_0578) {
    .name = "Retro Fighters D6 (2563:0578)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0578} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Retro_Fighters_Xbox_S4_Pro) { "Retro Fighters Xbox S4 Pro", HostProtocol::XboxOne, { {0x3964, 0x1082} } };
