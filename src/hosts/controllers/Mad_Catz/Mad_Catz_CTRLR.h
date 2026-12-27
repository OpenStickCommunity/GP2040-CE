#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_CTRLR_0738_5263) {
    .name = "Mad Catz CTRLR (0738:5263)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x5263} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_CTRLR_0738_5266) {
    .name = "Mad Catz CTRLR (0738:5266)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x5266} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
