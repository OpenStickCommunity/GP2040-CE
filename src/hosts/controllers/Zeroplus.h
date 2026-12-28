#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Game_Pad_4) { "Game:Pad 4", HostProtocol::PS4, { {0x0C12, 0x0E15} } };

HOST_CONTROLLER(Gator_Claw) {
    .name = "Gator Claw",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x57A8} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(P4_Gamepad) { "P4 Gamepad", HostProtocol::PS4, { {0x0C12, 0x0EF6} } };

HOST_CONTROLLER(Steel_Play_Metaltech_PS4_Controller) {
    .name = "Steel Play Metaltech PS4 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0E16} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Warrior_Joypad_JS083) {
    .name = "Warrior Joypad JS083",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x57AB} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Zeroplus_Adapter) {
    .name = "Zeroplus Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0005} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Zeroplus_Elite) { "Zeroplus Elite", HostProtocol::PS4, { {0x0C12, 0x1CF6} } };
HOST_CONTROLLER(Zeroplus_Original_Xbox_Controller) { "Zeroplus Original Xbox Controller", HostProtocol::XboxOriginal, { {0x0C12, 0x880A}, {0x0C12, 0x8810} } };
HOST_CONTROLLER(Zeroplus_P4) { "Zeroplus P4", HostProtocol::PS4, { {0x0C12, 0x0E10}, {0x0C12, 0x1E10} } };
HOST_CONTROLLER(Zeroplus_P4_Wired_Gamepad) { "Zeroplus P4 Wired Gamepad", HostProtocol::PS4, { {0x0C12, 0x0E13} } };

HOST_CONTROLLER(Zeroplus_PS3_Controller) {
    .name = "Zeroplus PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0713}, {0x0C12, 0x0EF9}, {0x0C12, 0xF11C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Zeroplus_PS4_Controller) { "Zeroplus PS4 Controller", HostProtocol::PS4, { {0x0C12, 0x2E18} } };

HOST_CONTROLLER(Zeroplus_PS4_Controller_HID) {
    .name = "Zeroplus PS4 Controller (HID)",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x0C12, 0x0708},
        {0x0C12, 0x0E18},
        {0x0C12, 0x0E1E},
        {0x0C12, 0x1CF2},
        {0x0C12, 0x1CF3},
        {0x0C12, 0x1CF4},
        {0x0C12, 0x1CF5},
        {0x0C12, 0x1E11},
        {0x0C12, 0x1E12},
        {0x0C12, 0x1E18},
        {0x0C12, 0x1E19},
        {0x0C12, 0x57A9},
        {0x0C12, 0x57AA},
    },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Zeroplus_Pro5) {
    .name = "Zeroplus Pro5",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x0E11} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Zeroplus_Xbox_360_Controller) { "Zeroplus Xbox 360 Controller", HostProtocol::Xbox360, { {0x0C12, 0x0EF8} } };
