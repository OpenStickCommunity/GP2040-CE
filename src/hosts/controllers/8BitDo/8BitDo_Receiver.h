#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Receiver) {
    .name = "8BitDo Receiver",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x2DC8, 0x3101},
        {0x2DC8, 0x3102},
        {0x2DC8, 0x3103},
        {0x2DC8, 0x3104},
    },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
