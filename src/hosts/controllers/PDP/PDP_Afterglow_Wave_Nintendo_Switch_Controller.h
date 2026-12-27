#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_Wave_Nintendo_Switch_Controller) {
    .name = "PDP Afterglow Wave Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x10F5, 0x018F} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
