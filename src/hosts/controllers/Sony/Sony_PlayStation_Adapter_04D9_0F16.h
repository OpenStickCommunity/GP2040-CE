#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PlayStation_Adapter_04D9_0F16) {
    .name = "Sony PlayStation Adapter (04D9:0F16)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D9, 0x0F16} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
