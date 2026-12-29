#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Be1_GC101_Controller_1_03) {
    .name = "Be1 GC101 Controller 1.03",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C3, 0x9107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Bigben_HID) {
    .name = "Bigben (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0902} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Bigben_Interactive_Xbox_360_Controller) { "Bigben Interactive Xbox 360 Controller", HostProtocol::Xbox360, { {0x146B, 0x0601} } };

HOST_CONTROLLER(Bigben_PS3_Controller_146B_0301) {
    .name = "Bigben PS3 Controller (146B:0301)",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0301} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Bigben_PS3_Controller_146B_5500) {
    .name = "Bigben PS3 Controller (146B:5500)",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x5500} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Bigben_Xbox_360) { "Bigben (Xbox 360)", HostProtocol::Xbox360, { {0x0F30, 0x0202} } };
HOST_CONTROLLER(Nacon_Asymmetric_Controller_146B_0D06) { "Nacon Asymmetric Controller (146B:0D06)", HostProtocol::PS4, { {0x146B, 0x0D06} } };
HOST_CONTROLLER(Nacon_Asymmetric_Controller_146B_1103) { "Nacon Asymmetric Controller (146B:1103)", HostProtocol::PS4, { {0x146B, 0x1103} } };
HOST_CONTROLLER(Nacon_Asymmetric_Controller_Xbox_360) { "Nacon Asymmetric Controller (Xbox 360)", HostProtocol::Xbox360, { {0x146B, 0x0609} } };
HOST_CONTROLLER(Nacon_Daija_Arcade_Stick_PS4) { "Nacon Daija Arcade Stick (PS4)", HostProtocol::PS4, { {0x146B, 0x0D09} } };
HOST_CONTROLLER(Nacon_Daija_Arcade_Stick_Xbox_360) { "Nacon Daija Arcade Stick (Xbox 360)", HostProtocol::Xbox360, { {0x146B, 0x0604} } };

HOST_CONTROLLER(Nacon_GC100_HID) {
    .name = "Nacon GC100 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x3285, 0x0C03} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Nacon_GC100_Xbox_360) { "Nacon GC100 (Xbox 360)", HostProtocol::Xbox360, { {0x3285, 0x0607} } };
HOST_CONTROLLER(Nacon_GC100XF) { "Nacon GC100XF", HostProtocol::Xbox360, { {0x11C9, 0x55F0} } };

HOST_CONTROLLER(Nacon_GC101_1_03) {
    .name = "Nacon GC101 1.03",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C2, 0x9107} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Nacon_GC400ES) {
    .name = "Nacon GC400ES",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0C01} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Nacon_Orange_Controller) {
    .name = "Nacon Orange Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0xA101} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b6,rightstick:b7,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Nacon_PS2_Controller) {
    .name = "Nacon PS2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0303} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Nacon_PS4_Compact_Controller) { "Nacon PS4 Compact Controller", HostProtocol::Xbox360, { {0x146B, 0x0603} } };
HOST_CONTROLLER(Nacon_PS4_Controller_in_Xbox_mode) { "Nacon PS4 Controller in Xbox mode", HostProtocol::Xbox360, { {0x146B, 0x0605} } };
HOST_CONTROLLER(Nacon_Revolution_3_PS4_Controller) { "Nacon Revolution 3 PS4 Controller", HostProtocol::XboxOne, { {0x146B, 0x0611} } };
HOST_CONTROLLER(Nacon_Revolution_5_Pro_PS4) { "Nacon Revolution 5 Pro (PS4)", HostProtocol::PS4, { {0x3285, 0x0D16}, {0x3285, 0x0D17} } };
HOST_CONTROLLER(Nacon_Revolution_5_Pro_PS5) { "Nacon Revolution 5 Pro (PS5)", HostProtocol::PS5, { {0x3285, 0x0D18}, {0x3285, 0x0D19} } };
HOST_CONTROLLER(Nacon_Revolution_Infinity_PS4_Controller) { "Nacon Revolution Infinity PS4 Controller", HostProtocol::PS4, { {0x146B, 0x0D10} } };
HOST_CONTROLLER(Nacon_Revolution_Unlimited_Pro_Controller) { "Nacon Revolution Unlimited Pro Controller", HostProtocol::PS4, { {0x146B, 0x0D08} } };

HOST_CONTROLLER(Nacon_Revolution_X_Unlimited) {
    .name = "Nacon Revolution X Unlimited",
    .protocol = HostProtocol::HID,
    .ids = { {0x3285, 0x0689} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Nacon_USB_Controller) {
    .name = "Nacon USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x146B, 0x0302} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Nacon_Xbox_360_Controller) { "Nacon Xbox 360 Controller", HostProtocol::Xbox360, { {0x146B, 0x0602}, {0x146B, 0x0606} } };
HOST_CONTROLLER(Revolution_Pro_Controller) { "Revolution Pro Controller", HostProtocol::PS4, { {0x146B, 0x0D01} } };
HOST_CONTROLLER(Revolution_Pro_Controller_2) { "Revolution Pro Controller 2", HostProtocol::PS4, { {0x146B, 0x0D02} } };
HOST_CONTROLLER(Revolution_Pro_Controller_3) { "Revolution Pro Controller 3", HostProtocol::PS4, { {0x146B, 0x0D13} } };
