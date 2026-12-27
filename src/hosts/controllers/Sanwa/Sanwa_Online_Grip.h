#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Online_Grip) {
    .name = "Sanwa Online Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5044} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b8,lefttrigger:b7,righttrigger:b9,"
        "back:b12,start:b14,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
