#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Onlive_Controller) {
    .name = "Onlive Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2378, 0x100A} },
    .mapping =
        "a:b15,b:b14,x:b13,y:b12,leftshoulder:b11,rightshoulder:b10,lefttrigger:a2,righttrigger:a5,"
        "back:b7,start:b6,leftstick:b9,rightstick:b8,guide:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
