#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Brook_Audio_Fighting_Board_PS3) {
    .name = "Brook Audio Fighting Board (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0E30} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Brook_Audio_Fighting_Board_PS4) {
    .name = "Brook Audio Fighting Board (PS4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0E31} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Brook_Mars_HID) {
    .name = "Brook Mars (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0E21} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Brook_Mars_PS4) { "Brook Mars (PS4)", HostProtocol::PS4, { {0x0C12, 0x0E20} } };

HOST_CONTROLLER(Brook_PS2_Adapter) {
    .name = "Brook PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0EF1} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b13,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Brook_Super_Converter) {
    .name = "Brook Super Converter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0C31} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Brook_Universal_Fighting_Board) {
    .name = "Brook Universal Fighting Board",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0EF7} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
