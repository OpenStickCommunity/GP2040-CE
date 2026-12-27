#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Lakeview_PS2_Controller_0925_8800) {
    .name = "Lakeview PS2 Controller (0925:8800)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x8800}, {0x0925, 0x8888} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
