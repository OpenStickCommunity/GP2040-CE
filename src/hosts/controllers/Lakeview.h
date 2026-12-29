#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Lakeview_PS2_Controller_0925_8800) {
    .name = "Lakeview PS2 Controller (0925:8800)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x8800}, {0x0925, 0x8888} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Lakeview_PS2_Controller_0925_8868) {
    .name = "Lakeview PS2 Controller (0925:8868)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x8868} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b5,rightshoulder:b7,lefttrigger:b4,righttrigger:b6,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Lakeview_PS3_Controller) {
    .name = "Lakeview PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x1801} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(MP_8866_Super_Dual_Box) {
    .name = "MP 8866 Super Dual Box",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x8866} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PS_SS_N64_Adapter) {
    .name = "PS SS N64 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x1700} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b5,rightshoulder:b7,lefttrigger:b9,"
        "start:b8,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2~,righty:a3",
};

HOST_CONTROLLER(SmartJoy_PlayStation_Adapter) {
    .name = "SmartJoy PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x0005} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
