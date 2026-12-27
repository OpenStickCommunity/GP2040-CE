#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Warrior_Joypad_JS083) {
    .name = "Warrior Joypad JS083",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x57AB} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
