#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(4Play_Adapter) {
    .name = "4Play Adapter",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x16D0, 0x0A60},
        {0x16D0, 0x0D04},
        {0x16D0, 0x0D05},
        {0x16D0, 0x0D06},
        {0x16D0, 0x0D07},
    },
    .mapping =
        "a:b1,b:b3,x:b0,y:b2,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b4,start:b5,leftstick:b14,rightstick:b15,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
