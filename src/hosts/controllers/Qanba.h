#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(3_In_1_Conversion_Box) {
    .name = "3 In 1 Conversion Box",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x010A}, {0x19FA, 0x8D91} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(GGE909_Recoil) {
    .name = "GGE909 Recoil",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x010B} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Qanba_2) {
    .name = "Qanba 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1101} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Qanba_2P) {
    .name = "Qanba 2P",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1102} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Qanba_Arcade_Stick_1008) {
    .name = "Qanba Arcade Stick 1008",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1100} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Qanba_Arcade_Stick_4018) {
    .name = "Qanba Arcade Stick 4018",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1116} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b8,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Qanba_Crystal) { "Qanba Crystal", HostProtocol::PS4, { {0x2C22, 0x2200} } };

HOST_CONTROLLER(Qanba_Dragon_PS3) {
    .name = "Qanba Dragon (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2502} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Qanba_Dragon_PS4) { "Qanba Dragon (PS4)", HostProtocol::PS4, { {0x2C22, 0x2500} } };
HOST_CONTROLLER(Qanba_Dragon_Xbox_360) { "Qanba Dragon (Xbox 360)", HostProtocol::Xbox360, { {0x2C22, 0x2503} } };
HOST_CONTROLLER(Qanba_Drone_HID) { "Qanba Drone (HID)", HostProtocol::HID, { {0x2C22, 0x2003} } };
HOST_CONTROLLER(Qanba_Drone_PS4) { "Qanba Drone (PS4)", HostProtocol::PS4, { {0x2C22, 0x2000} } };

HOST_CONTROLLER(Qanba_Drone_2_Arcade_Joystick_PS5) {
    .name = "Qanba Drone 2 Arcade Joystick (PS5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2010} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Qanba_Drone_2_Arcade_Joystick_PS4) {
    .name = "Qanba Drone 2 Arcade Joystick (PS4)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2012} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Qanba_Joystick) {
    .name = "Qanba Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1112} },
    .mapping =
        "a:b2,b:b0,x:b1,y:b3,leftshoulder:b5,rightshoulder:b7,lefttrigger:b4,righttrigger:b6,"
        "back:b10,start:b9,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Qanba_Joystick_Plus) {
    .name = "Qanba Joystick Plus",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1012} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b5,rightshoulder:b4,lefttrigger:b7,righttrigger:b6,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Qanba_Joystick_Q4RAF) {
    .name = "Qanba Joystick Q4RAF",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0401} },
    .mapping =
        "a:b5,b:b6,x:b1,y:b2,leftshoulder:b0,rightshoulder:b3,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Qanba_Obsidian_2C22_2300) { "Qanba Obsidian (2C22:2300)", HostProtocol::PS4, { {0x2C22, 0x2300} } };
HOST_CONTROLLER(Qanba_Obsidian_2C22_2302) { "Qanba Obsidian (2C22:2302)", HostProtocol::PS4, { {0x2C22, 0x2302} } };
HOST_CONTROLLER(Qanba_Obsidian_Xbox_360) { "Qanba Obsidian (Xbox 360)", HostProtocol::Xbox360, { {0x2C22, 0x2303} } };
HOST_CONTROLLER(Qanba_Obsidian_2) { "Qanba Obsidian 2", HostProtocol::PS4, { {0x2C22, 0x2702} } };

HOST_CONTROLLER(Qanba_USB_4_Axis_12_Button_Gamepad) {
    .name = "Qanba USB 4-Axis 12-Button Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x0107} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
