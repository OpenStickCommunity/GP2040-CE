#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Advantage_Nintendo_Switch_2_Controller) {
    .name = "PowerA Advantage Nintendo Switch 2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA720} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,misc2:b16,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
