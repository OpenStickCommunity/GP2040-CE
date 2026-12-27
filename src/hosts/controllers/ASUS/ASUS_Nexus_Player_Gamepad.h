#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ASUS_Nexus_Player_Gamepad) {
    .name = "ASUS Nexus Player Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x4500} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b9,leftstick:b7,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
