#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_3DO_Adapter) {
    .name = "Raphnet 3DO Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0023}, {0x289B, 0x0069} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b5,"
        "back:b4,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
