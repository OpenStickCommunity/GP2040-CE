#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_Virtua_Grip) {
    .name = "Sanwa Virtua Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x0663, 0x0102} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
    .windowsAxes = true,
};
