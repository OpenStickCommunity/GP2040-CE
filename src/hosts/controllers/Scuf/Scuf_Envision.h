#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Scuf_Envision) {
    .name = "Scuf Envision",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E95, 0x434B}, {0x2E95, 0x434D}, {0x2E95, 0x434E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,guide:b10,misc1:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};
