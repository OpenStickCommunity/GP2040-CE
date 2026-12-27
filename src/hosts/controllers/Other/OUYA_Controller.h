#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(OUYA_Controller) {
    .name = "OUYA Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2836, 0x0001} },
    .mapping =
        "a:b0,b:b3,x:b1,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:a5,"
        "leftstick:b6,rightstick:b7,guide:b14,"
        "dpup:b8,dpdown:b9,dpleft:b10,dpright:b11,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
