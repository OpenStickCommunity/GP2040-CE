#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_PS3_Controller_0E6F_0111) {
    .name = "Afterglow PS3 Controller (0E6F:0111)",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x0E6F, 0x0111},
        {0x0E6F, 0x0114},
        {0x0E6F, 0x0119},
        {0x0E6F, 0x011A},
        {0x0E6F, 0x6302},
    },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
