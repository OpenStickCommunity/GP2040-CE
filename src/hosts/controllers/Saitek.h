#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cyborg_V_3_Rumble_Pad) {
    .name = "Cyborg V.3 Rumble Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF622} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:+a3,righttrigger:-a3,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
};

HOST_CONTROLLER(Saitek_Cyborg_06A3_F51A) {
    .name = "Saitek Cyborg (06A3:F51A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF51A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:-a2,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Saitek_Cyborg_06A3_F623) {
    .name = "Saitek Cyborg (06A3:F623)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF623} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
};

HOST_CONTROLLER(Saitek_Dual_Analog) {
    .name = "Saitek Dual Analog",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x0112} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P150) {
    .name = "Saitek P150",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0510} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b2,lefttrigger:b6,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Saitek_P220) {
    .name = "Saitek P220",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0107} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b6,rightshoulder:b4,lefttrigger:b7,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Saitek_P2500_Force_Rumble) {
    .name = "Saitek P2500 Force Rumble",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xFF0C} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b11,start:b10,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P2600_06A3_5F0D) {
    .name = "Saitek P2600 (06A3:5F0D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x5F0D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P2600_06A3_FF0D) {
    .name = "Saitek P2600 (06A3:FF0D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xFF0D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Saitek_P2900) {
    .name = "Saitek P2900",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x040C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b12,leftstick:b10,rightstick:b11,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P3200) {
    .name = "Saitek P3200",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF518} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Saitek_P3200_Rumble_Pad_PC_Xbox_360) { "Saitek P3200 Rumble Pad - PC/Xbox 360", HostProtocol::Xbox360, { {0x0738, 0xCB03} } };

HOST_CONTROLLER(Saitek_P480_Rumble) {
    .name = "Saitek P480 Rumble",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x0110} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P880) {
    .name = "Saitek P880",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0109} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_P990) {
    .name = "Saitek P990",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x040B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Saitek_PS1000_PlayStation_Controller) {
    .name = "Saitek PS1000 PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0x0621} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Saitek_PS2700_PlayStation_Controller) {
    .name = "Saitek PS2700 PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x06A3, 0xF620} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
};

HOST_CONTROLLER(Saitek_Rumble) {
    .name = "Saitek Rumble",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x0111} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};
