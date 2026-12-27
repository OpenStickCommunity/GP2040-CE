#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PlayStation_Vita) {
    .name = "Sony PlayStation Vita",
    .protocol = HostProtocol::HID,
    .ids = { {0x054C, 0x1337} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:b12,dpdown:b13,dpleft:b15,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
