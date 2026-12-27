#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(EXEQ_RF_Gamepad) {
    .name = "EXEQ RF Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0801} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,leftstick:b8,rightstick:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
