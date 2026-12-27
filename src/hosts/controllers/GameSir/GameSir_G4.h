#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_G4_05AC_022D) {
    .name = "GameSir G4 (05AC:022D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x022D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameSir_G4_05AC_044D) {
    .name = "GameSir G4 (05AC:044D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x044D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
