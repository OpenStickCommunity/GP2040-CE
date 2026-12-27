#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(EMS_Production_PS2_Adapter) {
    .name = "EMS Production PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B43, 0x0003} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};
