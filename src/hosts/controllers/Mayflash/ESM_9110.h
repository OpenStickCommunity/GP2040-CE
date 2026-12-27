#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ESM_9110) {
    .name = "ESM 9110",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0xB700} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b4,righttrigger:b5,"
        "back:b7,start:b6,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
