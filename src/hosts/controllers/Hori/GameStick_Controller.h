#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameStick_Controller) {
    .name = "GameStick Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x1011} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
