#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_N64_Adapter_0079_954E) {
    .name = "Hyperkin N64 Adapter (0079:954E)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x954E} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b7,rightshoulder:b5,lefttrigger:a3,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(Hyperkin_N64_Adapter_2E24_0BFF) {
    .name = "Hyperkin N64 Adapter (2E24:0BFF)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x0BFF} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
