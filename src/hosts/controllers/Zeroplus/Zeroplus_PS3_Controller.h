#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_PS3_Controller) {
    .name = "Zeroplus PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0713}, {0x0C12, 0x0EF9}, {0x0C12, 0xF11C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
