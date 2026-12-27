#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Panthera_PS3) {
    .name = "Razer Panthera (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0402} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Panthera_PS4) {
    .name = "Razer Panthera (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x1532, 0x0401} },
};
