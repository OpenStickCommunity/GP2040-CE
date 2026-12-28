#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Buffalo_BSGP1601_Series) {
    .name = "Buffalo BSGP1601 Series",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x000B} },
    .mapping =
        "a:b5,b:b3,x:b4,y:b2,leftshoulder:b8,rightshoulder:b9,lefttrigger:b6,righttrigger:b7,"
        "back:b12,start:b13,leftstick:b10,rightstick:b11,guide:b15,misc1:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(iBuffalo_AC02_Arcade_Joystick) {
    .name = "iBuffalo AC02 Arcade Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x000E} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b5,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(iBuffalo_BSGP1204P_Series) {
    .name = "iBuffalo BSGP1204P Series",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x0010} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(iBuffalo_BSGP1204_Series) {
    .name = "iBuffalo BSGP1204 Series",
    .protocol = HostProtocol::HID,
    .ids = { {0x1DD8, 0x000F} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
