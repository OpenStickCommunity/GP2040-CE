#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Xiaomi_Black_Shark_L) {
    .name = "Xiaomi Black Shark (L)",
    .protocol = HostProtocol::HID,
    .ids = { {0xFFE0, 0x0102} },
    .mapping =
        "leftshoulder:b5,lefttrigger:b7,"
        "back:b0,"
        "dpup:b8,dpdown:b11,dpleft:b9,dpright:b10,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Xiaomi_Controller) {
    .name = "Xiaomi Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2717, 0x3144} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:a6,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Xiaomi_XMGP01YM_20BC_6050) {
    .name = "Xiaomi XMGP01YM (20BC:6050)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x6050} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,+lefty:+a2,-lefty:-a1,rightx:a3,+righty:+a5,-righty:-a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Xiaomi_XMGP01YM_2717_5033) {
    .name = "Xiaomi XMGP01YM (2717:5033)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2717, 0x5033} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
