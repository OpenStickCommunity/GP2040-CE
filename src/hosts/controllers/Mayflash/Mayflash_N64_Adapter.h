#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_N64_Adapter_0079_1879) {
    .name = "Mayflash N64 Adapter (0079:1879)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1879} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_N64_Adapter_2F24_00F4) {
    .name = "Mayflash N64 Adapter (2F24:00F4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x00F4} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_N64_Adapter_2F24_00F5) {
    .name = "Mayflash N64 Adapter (2F24:00F5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x00F5} },
    .mapping =
        "a:b2,b:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
