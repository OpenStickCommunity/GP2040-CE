#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Lite_SE) {
    .name = "8BitDo Lite SE",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5111} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
