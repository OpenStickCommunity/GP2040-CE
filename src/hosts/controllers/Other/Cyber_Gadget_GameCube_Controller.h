#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cyber_Gadget_GameCube_Controller) {
    .name = "Cyber Gadget GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0926, 0x8888} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,rightshoulder:b6,lefttrigger:a4,righttrigger:a5,"
        "start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3~",
};
