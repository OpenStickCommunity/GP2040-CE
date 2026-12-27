#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Onyx) {
    .name = "Hori Onyx",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0104} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
