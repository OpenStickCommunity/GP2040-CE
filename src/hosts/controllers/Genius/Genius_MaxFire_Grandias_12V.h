#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Genius_MaxFire_Grandias_12V) {
    .name = "Genius MaxFire Grandias 12V",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A5C, 0x3033} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b6,rightshoulder:b4,lefttrigger:b7,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
