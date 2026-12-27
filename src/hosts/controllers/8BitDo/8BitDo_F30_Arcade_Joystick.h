#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_1235_AB11) {
    .name = "8BitDo F30 Arcade Joystick (1235:AB11)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB11} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_2DC8_2810) {
    .name = "8BitDo F30 Arcade Joystick (2DC8:2810)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2810} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_2DC8_AB11) {
    .name = "8BitDo F30 Arcade Joystick (2DC8:AB11)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB11} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
