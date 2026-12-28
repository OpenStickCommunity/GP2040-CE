#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_64) {
    .name = "8BitDo 64",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3019} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Adapter) {
    .name = "8BitDo Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3100} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Adapter_2) {
    .name = "8BitDo Adapter 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3105} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Dogbone) {
    .name = "8BitDo Dogbone",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5109} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_F30) {
    .name = "8BitDo F30",
    .protocol = HostProtocol::HID,
    .ids = { {0x8000, 0x1002} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_1235_AB11) {
    .name = "8BitDo F30 Arcade Joystick (1235:AB11)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB11} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_2DC8_2810) {
    .name = "8BitDo F30 Arcade Joystick (2DC8:2810)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2810} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Joystick_2DC8_AB11) {
    .name = "8BitDo F30 Arcade Joystick (2DC8:AB11)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB11} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_F30_Arcade_Stick) {
    .name = "8BitDo F30 Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1080, 0x0009} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_FC30_Pro_2DC8_3810) {
    .name = "8BitDo FC30 Pro (2DC8:3810)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3810} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_FC30_Pro_2DC8_9000) {
    .name = "8BitDo FC30 Pro (2DC8:9000)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a4,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_GameCube) {
    .name = "8BitDo GameCube",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x286A} },
    .mapping =
        "a:b0,b:b3,x:b1,y:b4,rightshoulder:b10,lefttrigger:a5,righttrigger:a4,"
        "start:b11,leftstick:b13,rightstick:b14,paddle1:b9,paddle2:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Lite_2) {
    .name = "8BitDo Lite 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5112} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Lite_SE) {
    .name = "8BitDo Lite SE",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5111} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_M30_0CA3_0024) {
    .name = "8BitDo M30 (0CA3:0024)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0024} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b4,lefttrigger:b5,righttrigger:b7,"
        "start:b8,guide:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_0651) {
    .name = "8BitDo M30 (2DC8:0651)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x0651} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,guide:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5001) {
    .name = "8BitDo M30 (2DC8:5001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5001} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,rightshoulder:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5006) {
    .name = "8BitDo M30 (2DC8:5006)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5006} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b8,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b11,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_M30_2DC8_5101) {
    .name = "8BitDo M30 (2DC8:5101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5101} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,rightshoulder:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_M30_Xbox_One) { "8BitDo M30 (Xbox One)", HostProtocol::XboxOne, { {0x2DC8, 0x200A} } };

HOST_CONTROLLER(8BitDo_Micro) {
    .name = "8BitDo Micro",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9020} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N30_2DC8_02E0) {
    .name = "8BitDo N30 (2DC8:02E0)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x02E0} },
    .mapping =
        "a:b0,b:b1,"
        "back:b7,start:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_N30_2DC8_1003) {
    .name = "8BitDo N30 (2DC8:1003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x1003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b9,lefttrigger:b6,righttrigger:b8,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(8BitDo_N30_2DC8_1080) {
    .name = "8BitDo N30 (2DC8:1080)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x1080} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_N30_2DC8_2820) {
    .name = "8BitDo N30 (2DC8:2820)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2820} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_N30_2DC8_5104) {
    .name = "8BitDo N30 (2DC8:5104)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5104} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N30_Pro_2_2DC8_2865) {
    .name = "8BitDo N30 Pro 2 (2DC8:2865)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2865} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N30_Pro_2_2DC8_9015) {
    .name = "8BitDo N30 Pro 2 (2DC8:9015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9015} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a4,righttrigger:a5,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N64_2DC8_2869) {
    .name = "8BitDo N64 (2DC8:2869)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2869} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "start:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_N64_2DC8_3830) {
    .name = "8BitDo N64 (2DC8:3830)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3830}, {0x2DC8, 0x9002} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b10,"
        "start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b9,-rightx:b4,+righty:b3,-righty:b8",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_NEOGEO_2DC8_9025) {
    .name = "8BitDo NEOGEO (2DC8:9025)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9025} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_NEOGEO_2DC8_9026) {
    .name = "8BitDo NEOGEO (2DC8:9026)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9026} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
};

HOST_CONTROLLER(8BitDo_NES30_1235_AB12) {
    .name = "8BitDo NES30 (1235:AB12)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB12} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_NES30_2DC8_AB12) {
    .name = "8BitDo NES30 (2DC8:AB12)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB12} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_NES30_Pro_2002_9000) {
    .name = "8BitDo NES30 Pro (2002:9000)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2002, 0x9000}, {0x2DC8, 0x9001}, {0x3820, 0x0009} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_NES30_Pro_2DC8_3820) {
    .name = "8BitDo NES30 Pro (2DC8:3820)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3820} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_P30_2DC8_5107) {
    .name = "8BitDo P30 (2DC8:5107)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_P30_2DC8_5108) {
    .name = "8BitDo P30 (2DC8:5108)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5108} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_3010) {
    .name = "8BitDo Pro 2 (2DC8:3010)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3010}, {0x2DC8, 0x6006} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_6003) {
    .name = "8BitDo Pro 2 (2DC8:6003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6003} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_6103) {
    .name = "8BitDo Pro 2 (2DC8:6103)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6103} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Pro_2_Xbox_360) { "8BitDo Pro 2 (Xbox 360)", HostProtocol::Xbox360, { {0x2DC8, 0x2000} } };
HOST_CONTROLLER(8BitDo_Pro_2_Wired_Controller_for_Xbox) { "8BitDo Pro 2 Wired Controller for Xbox", HostProtocol::XboxOne, { {0x2DC8, 0x201E} } };

HOST_CONTROLLER(8BitDo_Pro_3) {
    .name = "8BitDo Pro 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6009} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b17,paddle2:b16,paddle3:b2,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Receiver) {
    .name = "8BitDo Receiver",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x2DC8, 0x3101},
        {0x2DC8, 0x3102},
        {0x2DC8, 0x3103},
        {0x2DC8, 0x3104},
    },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_S30) {
    .name = "8BitDo S30",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6728} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b8,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "start:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SF30) {
    .name = "8BitDo SF30",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3001} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SF30_Pro_2DC8_6000) {
    .name = "8BitDo SF30 Pro (2DC8:6000)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SF30_Pro_2DC8_6100) {
    .name = "8BitDo SF30 Pro (2DC8:6100)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6100} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SFC30) {
    .name = "8BitDo SFC30",
    .protocol = HostProtocol::HID,
    .ids = { {0x2810, 0x0009}, {0x2DC8, 0x2830}, {0x2DC8, 0xAB21} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_2840) {
    .name = "8BitDo SN30 (2DC8:2840)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2840}, {0x2DC8, 0x9012} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_2862) {
    .name = "8BitDo SN30 (2DC8:2862)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2862}, {0x2DC8, 0x3000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_5103) {
    .name = "8BitDo SN30 (2DC8:5103)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x5103} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_2DC8_AB20) {
    .name = "8BitDo SN30 (2DC8:AB20)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0xAB20} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_2100) {
    .name = "8BitDo SN30 Pro (2DC8:2100)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2100} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_2101) {
    .name = "8BitDo SN30 Pro (2DC8:2101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x2101} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_6001) {
    .name = "8BitDo SN30 Pro (2DC8:6001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6001} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_Pro_2DC8_6101) {
    .name = "8BitDo SN30 Pro (2DC8:6101)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6101} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SN30_Pro_Plus) {
    .name = "8BitDo SN30 Pro Plus",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6002}, {0x2DC8, 0x6102} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_SNES30) {
    .name = "8BitDo SNES30",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB20} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3011) {
    .name = "8BitDo Ultimate (2DC8:3011)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3011} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b26,paddle1:b24,paddle2:b25,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3012) {
    .name = "8BitDo Ultimate (2DC8:3012)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3013) {
    .name = "8BitDo Ultimate (2DC8:3013)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3013} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b26,paddle1:b23,paddle2:b19,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_6007) {
    .name = "8BitDo Ultimate (2DC8:6007)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6007} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_Xbox_360) { "8BitDo Ultimate (Xbox 360)", HostProtocol::Xbox360, { {0x2DC8, 0x3106} } };

HOST_CONTROLLER(8BitDo_Ultimate_2_HID) {
    .name = "8BitDo Ultimate 2 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b17,paddle2:b16,paddle3:b2,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2_Xbox_360) { "8BitDo Ultimate 2 (Xbox 360)", HostProtocol::Xbox360, { {0x2DC8, 0x310B} } };

HOST_CONTROLLER(8BitDo_Ultimate_2C_2DC8_301B) {
    .name = "8BitDo Ultimate 2C (2DC8:301B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x301B}, {0x2DC8, 0x301D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b5,paddle2:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2C_2DC8_301C) {
    .name = "8BitDo Ultimate 2C (2DC8:301C)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x301C} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Ultimate_2C_Xbox_One) { "8BitDo Ultimate 2C (Xbox One)", HostProtocol::XboxOne, { {0x2DC8, 0x310A} } };

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3015) {
    .name = "8BitDo Ultimate C (2DC8:3015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3015} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3016) {
    .name = "8BitDo Ultimate C (2DC8:3016)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3016} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_2DC8_3017) {
    .name = "8BitDo Ultimate C (2DC8:3017)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3017} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_C_Xbox_360) { "8BitDo Ultimate C (Xbox 360)", HostProtocol::Xbox360, { {0x2DC8, 0x2025} } };
HOST_CONTROLLER(8BitDo_Ultimate_Mini_Wired_Xbox_Controller) { "8BitDo Ultimate Mini Wired Xbox Controller", HostProtocol::Xbox360, { {0x2DC8, 0x2019} } };
HOST_CONTROLLER(8BitDo_Ultimate_Wired_Controller_for_Xbox) { "8BitDo Ultimate Wired Controller for Xbox", HostProtocol::XboxOne, { {0x2DC8, 0x2002} } };

HOST_CONTROLLER(8BitDo_Zero) {
    .name = "8BitDo Zero",
    .protocol = HostProtocol::HID,
    .ids = { {0x05A0, 0x3232} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(8BitDo_Zero_2_2DC8_3230) {
    .name = "8BitDo Zero 2 (2DC8:3230)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3230} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a31",
};

HOST_CONTROLLER(8BitDo_Zero_2_2DC8_9018) {
    .name = "8BitDo Zero 2 (2DC8:9018)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x9018} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
