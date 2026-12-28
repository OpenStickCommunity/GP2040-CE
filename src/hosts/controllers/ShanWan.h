#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BSP_Y04) {
    .name = "BSP Y04",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0676} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(HJD_X) {
    .name = "HJD X",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0526} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Redgear) {
    .name = "Redgear",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0580} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Redragon_Saturn) {
    .name = "Redragon Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0523} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(ShanWan_Gamepad_2563_0527) {
    .name = "ShanWan Gamepad (2563:0527)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0527} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b9,lefttrigger:b7,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(ShanWan_Gamepad_2563_0575) {
    .name = "ShanWan Gamepad (2563:0575)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0575} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(ShanWan_PS_Controller) {
    .name = "ShanWan PS Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x0623} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
