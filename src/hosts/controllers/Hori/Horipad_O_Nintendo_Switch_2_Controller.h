#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_O_Nintendo_Switch_2_Controller) {
    .name = "Horipad O Nintendo Switch 2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0202} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,misc2:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
