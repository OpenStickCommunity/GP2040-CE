#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Battalife_Joystick) {
    .name = "Battalife Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5213} },
    .mapping =
        "a:b6,b:b7,x:b4,y:b5,leftshoulder:b0,rightshoulder:b1,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Beitong_A1T2_BFM) {
    .name = "Beitong A1T2 BFM",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x504D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Beitong_G3) {
    .name = "Beitong G3",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x5052} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b15,leftstick:b13,rightstick:b5,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Betop_2126F) {
    .name = "Betop 2126F",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x1260} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Betop_Controller_0079_0007) {
    .name = "Betop Controller (0079:0007)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0007}, {0x8380, 0x0003} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Betop_Controller_11C0_5505) {
    .name = "Betop Controller (11C0:5505)",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x11C0, 0x5505},
        {0x11C0, 0x5506},
        {0x20BC, 0x1263},
        {0x20BC, 0x2163},
    },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Betop_Controller_20BC_1264) {
    .name = "Betop Controller (20BC:1264)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x1264} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b30,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Satechi_Controller) {
    .name = "Satechi Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5100} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
