#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Jess_Technology_Controller) {
    .name = "Jess Technology Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x22BA, 0x1020} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
