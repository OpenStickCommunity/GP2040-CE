#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ESM_9110) {
    .name = "ESM 9110",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0xB700} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b4,righttrigger:b5,"
        "back:b7,start:b6,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(JYS_Adapter_2F24_002D) {
    .name = "JYS Adapter (2F24:002D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x002D} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(JYS_Adapter_2F24_008A) {
    .name = "JYS Adapter (2F24:008A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x008A} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Adapter) {
    .name = "Mayflash Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3013} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,leftshoulder:b12,rightshoulder:b14,lefttrigger:b16,"
        "back:b16,start:b18,"
        "dpup:h0.4,dpdown:h0.8,dpleft:h0.2,dpright:h0.1,"
        "leftx:a0,lefty:a2,rightx:a6~,righty:a4",
};

HOST_CONTROLLER(Mayflash_Arcade_Stick) {
    .name = "Mayflash Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x2801} },
    .mapping =
        "a:b1,b:b2,x:b5,y:b6,leftshoulder:b0,rightshoulder:b3,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_F101) {
    .name = "Mayflash F101",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x0037} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_F300_Elite_Arcade_Joystick) {
    .name = "Mayflash F300 Elite Arcade Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x0039} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_GameCube_Adapter) {
    .name = "Mayflash GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1843} },
    .mapping =
        "a:b4,b:b0,x:b8,y:b12,rightshoulder:b28,lefttrigger:a12,righttrigger:a16,"
        "start:b36,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a20,righty:a8",
};

HOST_CONTROLLER(Mayflash_GameCube_Controller) {
    .name = "Mayflash GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1844} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(Mayflash_Magic_NS_0079_18D2) {
    .name = "Mayflash Magic NS (0079:18D2)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x18D2} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Magic_NS_20D6_A710) {
    .name = "Mayflash Magic NS (20D6:A710)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA710} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Magic_NS_2F24_0073) {
    .name = "Mayflash Magic NS (2F24:0073)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x0073} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Magic_S_Pro) { "Mayflash Magic S Pro", HostProtocol::Xbox360, { {0x2F24, 0x00F7} } };

HOST_CONTROLLER(Mayflash_N64_Adapter_0079_1879) {
    .name = "Mayflash N64 Adapter (0079:1879)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1879} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_N64_Adapter_2F24_00F4) {
    .name = "Mayflash N64 Adapter (2F24:00F4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x00F4} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_N64_Adapter_2F24_00F5) {
    .name = "Mayflash N64 Adapter (2F24:00F5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x00F5} },
    .mapping =
        "a:b2,b:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_Saturn_Adapter) {
    .name = "Mayflash Saturn Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3010} },
    .mapping =
        "a:b0,b:b2,x:b6,y:b8,leftshoulder:b10,rightshoulder:b12,lefttrigger:b14,righttrigger:b4,"
        "start:b18,"
        "dpup:b24,dpdown:b28,dpleft:b30,dpright:b26",
};

HOST_CONTROLLER(Mayflash_USB_Controller) {
    .name = "Mayflash USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x006E} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b8,rightshoulder:b9,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mayflash_Wii_Classic_Adapter) {
    .name = "Mayflash Wii Classic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x03E8} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b10,"
        "dpup:b11,dpdown:b13,dpleft:b12,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mayflash_Wii_DolphinBar) {
    .name = "Mayflash Wii DolphinBar",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1803} },
    .mapping =
        "a:b8,b:b12,x:b0,y:b4,leftshoulder:b16,rightshoulder:b20,lefttrigger:b24,righttrigger:b28,"
        "back:b32,start:b36,guide:b44,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a8,righty:a12",
};

HOST_CONTROLLER(Mayflash_Wii_U_Pro_Adapter) {
    .name = "Mayflash Wii U Pro Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1800} },
    .mapping =
        "a:b4,b:b8,x:b0,y:b12,leftshoulder:b16,rightshoulder:b20,lefttrigger:b24,righttrigger:b28,"
        "back:b32,start:b36,leftstick:b40,rightstick:b44,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a8,righty:a12",
};

HOST_CONTROLLER(Mayflash_Xbox_Controller) { "Mayflash Xbox Controller", HostProtocol::XboxOne, { {0x2F24, 0x002E}, {0x2F24, 0x0050} } };
