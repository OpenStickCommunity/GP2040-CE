#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Orange_Controller) {
    .name = "Nacon Orange Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0xA101} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b6,rightstick:b7,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
