#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(AtGames_Legends_Gamer_Pro) {
    .name = "AtGames Legends Gamer Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0838, 0x8918} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b13,rightshoulder:b5,lefttrigger:b14,righttrigger:b7,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};
