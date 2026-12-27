#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_Kaleid_Flux) {
    .name = "GameSir Kaleid Flux",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1097} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
