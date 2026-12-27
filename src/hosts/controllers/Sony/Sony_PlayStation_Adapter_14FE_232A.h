#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PlayStation_Adapter_14FE_232A) {
    .name = "Sony PlayStation Adapter (14FE:232A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x14FE, 0x232A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
