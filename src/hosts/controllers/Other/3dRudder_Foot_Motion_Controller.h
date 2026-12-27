#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(3dRudder_Foot_Motion_Controller) {
    .name = "3dRudder Foot Motion Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DFA, 0x0001} },
    .mapping =
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};
