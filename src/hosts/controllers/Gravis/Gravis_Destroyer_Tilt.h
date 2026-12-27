#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Gravis_Destroyer_Tilt) {
    .name = "Gravis Destroyer Tilt",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
    .windowsAxes = true,
};
