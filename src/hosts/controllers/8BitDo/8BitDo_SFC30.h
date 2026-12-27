#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_SFC30) {
    .name = "8BitDo SFC30",
    .protocol = HostProtocol::HID,
    .ids = { {0x2810, 0x0009}, {0x2DC8, 0x2830}, {0x2DC8, 0xAB21} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
