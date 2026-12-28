#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sanwa_4Button) {
    .name = "Sanwa 4Button",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD110} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Easy_Grip) {
    .name = "Sanwa Easy Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5202} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Micro_Grip_P3) {
    .name = "Sanwa Micro Grip P3",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5043} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Micro_Grip_Pro_11C0_5041) {
    .name = "Sanwa Micro Grip Pro (11C0:5041)",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5041} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Micro_Grip_Pro_1241_5045) {
    .name = "Sanwa Micro Grip Pro (1241:5045)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1241, 0x5045} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a1,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Online_Grip) {
    .name = "Sanwa Online Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5044} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b8,lefttrigger:b7,righttrigger:b9,"
        "back:b12,start:b14,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_PlayOnline_Mobile) {
    .name = "Sanwa PlayOnline Mobile",
    .protocol = HostProtocol::HID,
    .ids = { {0x0773, 0x0104} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Sanwa_PlayStation_Adapter) {
    .name = "Sanwa PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0D9D, 0x3011} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Smart_Grip_II) {
    .name = "Sanwa Smart Grip II",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2061} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sanwa_Virtua_Grip) {
    .name = "Sanwa Virtua Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x0663, 0x0102} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
    .windowsAxes = true,
};
