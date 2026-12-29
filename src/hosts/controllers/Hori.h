#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameStick_Controller) {
    .name = "GameStick Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x1011} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hatsune_Miku_Sho_PS3_Controller) {
    .name = "Hatsune Miku Sho PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0049} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_DOA) { "Hori DOA", HostProtocol::Xbox360, { {0x0F0D, 0x000A} } };
HOST_CONTROLLER(Hori_Dragon_Quest_Slime_Controller) { "Hori Dragon Quest Slime Controller", HostProtocol::Xbox360, { {0x0F0D, 0x00DB} } };
HOST_CONTROLLER(Hori_EDGE_301) { "Hori EDGE 301", HostProtocol::Xbox360, { {0x0F0D, 0x006D} } };
HOST_CONTROLLER(Hori_EXT) { "Hori EXT", HostProtocol::Xbox360, { {0x0F0D, 0x000C} } };
HOST_CONTROLLER(Hori_Fighting_Commander) { "Hori Fighting Commander", HostProtocol::XboxOne, { {0x0F0D, 0x00C5} } };

HOST_CONTROLLER(Hori_Fighting_Commander_3) {
    .name = "Hori Fighting Commander 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0025} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fighting_Commander_3_Pro) {
    .name = "Hori Fighting Commander 3 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x002D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Fighting_Commander_4_PS3) {
    .name = "Hori Fighting Commander 4 (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x005F} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Fighting_Commander_4_PS4) { "Hori Fighting Commander 4 (PS4)", HostProtocol::PS4, { {0x0F0D, 0x005E} } };
HOST_CONTROLLER(Hori_Fighting_Commander_ONE) { "Hori Fighting Commander ONE", HostProtocol::Xbox360, { {0x24C6, 0x5510} } };
HOST_CONTROLLER(Hori_Fighting_Commander_Octa_PS4) { "Hori Fighting Commander Octa (PS4)", HostProtocol::PS4, { {0x0F0D, 0x0162} } };
HOST_CONTROLLER(Hori_Fighting_Commander_Octa_PS5) { "Hori Fighting Commander Octa (PS5)", HostProtocol::PS5, { {0x0F0D, 0x0163} } };
HOST_CONTROLLER(Hori_Fighting_Commander_Octa_Xbox_360) { "Hori Fighting Commander Octa (Xbox 360)", HostProtocol::Xbox360, { {0x0F0D, 0x0164} } };
HOST_CONTROLLER(Hori_Fighting_Commander_Octa_Xbox_One) { "Hori Fighting Commander Octa (Xbox One)", HostProtocol::XboxOne, { {0x0F0D, 0x0150} } };

HOST_CONTROLLER(Hori_Fighting_Commander_PS3_Controller_0F0D_0051) {
    .name = "Hori Fighting Commander PS3 Controller (0F0D:0051)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0051} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fighting_Commander_PS3_Controller_0F0D_0085) {
    .name = "Hori Fighting Commander PS3 Controller (0F0D:0085)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0085} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Fighting_Commander_PS4) { "Hori Fighting Commander PS4", HostProtocol::PS4, { {0x0F0D, 0x0084} } };
HOST_CONTROLLER(Hori_Fighting_Commander_Xbox_360_Controller) { "Hori Fighting Commander Xbox 360 Controller", HostProtocol::Xbox360, { {0x0F0D, 0x0086}, {0x0F0D, 0x00BA} } };
HOST_CONTROLLER(Hori_Fighting_Edge) { "Hori Fighting Edge", HostProtocol::Xbox360, { {0x24C6, 0x5503} } };
HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_PS4) { "Hori Fighting Stick Alpha (PS4)", HostProtocol::PS4, { {0x0F0D, 0x011C} } };
HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_PS5) { "Hori Fighting Stick Alpha (PS5)", HostProtocol::PS5, { {0x0F0D, 0x0184} } };
HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_Xbox_360) { "Hori Fighting Stick Alpha (Xbox 360)", HostProtocol::Xbox360, { {0x0F0D, 0x011E} } };
HOST_CONTROLLER(Hori_Fighting_Stick_EX2B) { "Hori Fighting Stick EX2B", HostProtocol::Xbox360, { {0x1BAD, 0xF505} } };
HOST_CONTROLLER(Hori_Fighting_Stick_VX_Alt) { "Hori Fighting Stick VX Alt", HostProtocol::Xbox360, { {0x24C6, 0x5502} } };

HOST_CONTROLLER(Hori_Fighting_Stick_mini_4_PS3) {
    .name = "Hori Fighting Stick mini 4 (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0088} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Fighting_Stick_mini_4_PS4) { "Hori Fighting Stick mini 4 (PS4)", HostProtocol::PS4, { {0x0F0D, 0x0087} } };
HOST_CONTROLLER(Hori_Fighting_Stick_mini_4_kai) { "Hori Fighting Stick mini 4 kai", HostProtocol::Xbox360, { {0x0F0D, 0x00ED} } };

HOST_CONTROLLER(Hori_Fightstick) {
    .name = "Hori Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0010} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Fightstick_3W) {
    .name = "Hori Fightstick 3W",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0032} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fightstick_4) { "Hori Fightstick 4", HostProtocol::XboxOne, { {0x0F0D, 0x00C0} } };
HOST_CONTROLLER(Hori_Fightstick_EX2) { "Hori Fightstick EX2", HostProtocol::Xbox360, { {0x0F0D, 0x000D} } };

HOST_CONTROLLER(Hori_Fightstick_Mini) {
    .name = "Hori Fightstick Mini",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0137} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:a5,"
        "back:b6,start:b7,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Fightstick_Mini_3) {
    .name = "Hori Fightstick Mini 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0040} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b5,rightshoulder:b7,lefttrigger:b4,righttrigger:b6,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fightstick_V3_0F0D_0021) {
    .name = "Hori Fightstick V3 (0F0D:0021)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0021} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fightstick_V3_0F0D_0027) {
    .name = "Hori Fightstick V3 (0F0D:0027)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0027} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Fightstick_VX) { "Hori Fightstick VX", HostProtocol::Xbox360, { {0x1BAD, 0xF503} } };
HOST_CONTROLLER(Hori_GEM_Xbox_Controller) { "Hori GEM Xbox Controller", HostProtocol::Xbox360, { {0x24C6, 0x550D} } };

HOST_CONTROLLER(Hori_Gem_Pad_3) {
    .name = "Hori Gem Pad 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x004D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Grip_TAC4) { "Hori Grip TAC4", HostProtocol::PS4, { {0x0F0D, 0x00A0} } };

HOST_CONTROLLER(Hori_Hatsune_Miku_39S) {
    .name = "Hori Hatsune Miku 39S",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00FB} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Miku_Project_Diva_X_HD_0F0D_00A5) {
    .name = "Hori Miku Project Diva X HD (0F0D:00A5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00A5} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Miku_Project_Diva_X_HD_0F0D_00A6) {
    .name = "Hori Miku Project Diva X HD (0F0D:00A6)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00A6} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Mini_Hatsune_Miku_FT) {
    .name = "Hori Mini Hatsune Miku FT",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0101} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Mini_Wired_Gamepad) { "Hori Mini Wired Gamepad", HostProtocol::PS4, { {0x0F0D, 0x00EE} } };

HOST_CONTROLLER(Hori_Onyx) {
    .name = "Hori Onyx",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0104} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_PAD_A) { "Hori PAD A", HostProtocol::Xbox360, { {0x24C6, 0x5508} } };

HOST_CONTROLLER(Hori_PC_Engine_Mini_Controller) {
    .name = "Hori PC Engine Mini Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0138} },
    .mapping =
        "a:b1,b:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_PS4_Controller_Light) { "Hori PS4 Controller Light", HostProtocol::PS4, { {0x0F0D, 0x0123} } };

HOST_CONTROLLER(Hori_Pad_3) {
    .name = "Hori Pad 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0054} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Pad_3_Turbo) {
    .name = "Hori Pad 3 Turbo",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0009} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Pokken_Tournament_DX_Pro) {
    .name = "Hori Pokken Tournament DX Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0092} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_3) {
    .name = "Hori Real Arcade Pro 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0011} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_3P) {
    .name = "Hori Real Arcade Pro 3P",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0026} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_3W) {
    .name = "Hori Real Arcade Pro 3W",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x004B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_0F0D_006A) {
    .name = "Hori Real Arcade Pro 4 (0F0D:006A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x006A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_0F0D_006B) {
    .name = "Hori Real Arcade Pro 4 (0F0D:006B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x006B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_0F0D_008B) {
    .name = "Hori Real Arcade Pro 4 (0F0D:008B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x008B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_VLX_0F0D_006F) {
    .name = "Hori Real Arcade Pro 4 VLX (0F0D:006F)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x006F} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_4_VLX_0F0D_0070) {
    .name = "Hori Real Arcade Pro 4 VLX (0F0D:0070)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0070} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_EX) { "Hori Real Arcade Pro. EX", HostProtocol::Xbox360, { {0x1BAD, 0xF504} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_EXSE) { "Hori Real Arcade Pro EXSE", HostProtocol::Xbox360, { {0x0F0D, 0x0016} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_EX_Premium_VLX) { "Hori Real Arcade Pro.EX Premium VLX", HostProtocol::Xbox360, { {0x1BAD, 0xF506} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_Hayabusa_USA_Xbox_One) { "Hori Real Arcade Pro Hayabusa (USA) Xbox One", HostProtocol::XboxOne, { {0x0F0D, 0x0063} } };

HOST_CONTROLLER(Hori_Real_Arcade_Pro_N3) {
    .name = "Hori Real Arcade Pro N3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x003D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b10,rightshoulder:b5,lefttrigger:b11,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b4,rightstick:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_N4) { "Hori Real Arcade Pro N4", HostProtocol::Xbox360, { {0x0F0D, 0x00AE} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_P4) { "Hori Real Arcade Pro P4", HostProtocol::Xbox360, { {0x0F0D, 0x008C} } };

HOST_CONTROLLER(Hori_Real_Arcade_Pro_S) {
    .name = "Hori Real Arcade Pro S",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00D8} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b9,rightshoulder:b10,lefttrigger:a4,righttrigger:a5,"
        "back:b4,start:b6,leftstick:b7,rightstick:b8,"
        "dpup:b11,dpdown:b12,dpleft:b13,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_V3) {
    .name = "Hori Real Arcade Pro V3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0022} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_V4_0F0D_005B) {
    .name = "Hori Real Arcade Pro V4 (0F0D:005B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x005B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_V4_0F0D_005C) {
    .name = "Hori Real Arcade Pro V4 (0F0D:005C)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x005C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_VHS) {
    .name = "Hori Real Arcade Pro VHS",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00AF} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:a5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hori_Real_Arcade_Pro_VX) { "Hori Real Arcade Pro VX", HostProtocol::Xbox360, { {0x0F0D, 0x001B}, {0x1BAD, 0xF502} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_VX_SA) { "Hori Real Arcade Pro VX-SA", HostProtocol::Xbox360, { {0x24C6, 0x5501} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_V_Hayabusa) { "Hori Real Arcade Pro V Hayabusa", HostProtocol::PS4, { {0x0F0D, 0x008A} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_V_Kai_360) { "Hori Real Arcade Pro V Kai 360", HostProtocol::Xbox360, { {0x24C6, 0x550E} } };
HOST_CONTROLLER(Hori_Real_Arcade_Pro_V_Kai_Xbox_One) { "Hori Real Arcade Pro V Kai Xbox One", HostProtocol::XboxOne, { {0x0F0D, 0x0078} } };

HOST_CONTROLLER(Hori_Real_Arcade_Pro_for_Nintendo_Switch) {
    .name = "Hori Real Arcade Pro for Nintendo Switch",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00AA} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_SOULCALIBUR_V_Stick) { "Hori SOULCALIBUR V Stick", HostProtocol::Xbox360, { {0x24C6, 0x5506} } };

HOST_CONTROLLER(Hori_Split_Pad_Fit_HID) {
    .name = "Hori Split Pad Fit (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0200} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Split_Pad_Fit_Xbox_360) { "Hori Split Pad Fit (Xbox 360)", HostProtocol::Xbox360, { {0x0F0D, 0x0185} } };
HOST_CONTROLLER(Hori_TAC_Pro) { "Hori TAC Pro", HostProtocol::PS4, { {0x0F0D, 0x009C} } };
HOST_CONTROLLER(Hori_Taiko_Controller) { "Hori Taiko Controller", HostProtocol::PS4, { {0x0F0D, 0x00C9} } };
HOST_CONTROLLER(Hori_Taiko_Controller_DX_PS5) { "Hori Taiko Controller DX (PS5)", HostProtocol::PS5, { {0x0F0D, 0x01B0} } };
HOST_CONTROLLER(Hori_Taiko_Controller_DX_Xbox_360) { "Hori Taiko Controller DX (Xbox 360)", HostProtocol::Xbox360, { {0x0F0D, 0x01B1} } };
HOST_CONTROLLER(Hori_Taiko_Controller_For_Switch) { "Hori Taiko Controller For Switch", HostProtocol::HID, { {0x0F0D, 0x00F0} } };
HOST_CONTROLLER(Hori_Xbox_360_Controller) { "Hori Xbox 360 Controller", HostProtocol::Xbox360, { {0x0F0D, 0x00A4}, {0x0F0D, 0x00B1} } };
HOST_CONTROLLER(Hori_Xbox_360_EX_2_with_Turbo) { "Hori Xbox 360 EX 2 with Turbo", HostProtocol::Xbox360, { {0x24C6, 0x5500} } };

HOST_CONTROLLER(Horipad_3TP) {
    .name = "Horipad 3TP",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0064} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_3W) {
    .name = "Horipad 3W",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0013} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_4_PS3) {
    .name = "Horipad 4 (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x006E} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Horipad_4_PS4) { "Horipad 4 (PS4)", HostProtocol::PS4, { {0x0F0D, 0x0066} } };
HOST_CONTROLLER(Horipad_4_FPS) { "Horipad 4 FPS", HostProtocol::PS4, { {0x0F0D, 0x0055} } };

HOST_CONTROLLER(Horipad_A) {
    .name = "Horipad A",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0042} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_Nintendo_Switch_Controller_0F0D_00C1) {
    .name = "Horipad Nintendo Switch Controller (0F0D:00C1)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00C1} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Horipad_Nintendo_Switch_Controller_0F0D_00F6) {
    .name = "Horipad Nintendo Switch Controller (0F0D:00F6)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00F6} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Horipad_O_Nintendo_Switch_2_Controller) {
    .name = "Horipad O Nintendo Switch 2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0202} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,misc2:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_One) { "Horipad One", HostProtocol::XboxOne, { {0x0F0D, 0x0067} } };

HOST_CONTROLLER(Horipad_Steam_0F0D_0196) {
    .name = "Horipad Steam (0F0D:0196)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0196} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc2:b2,paddle1:b5,paddle2:b15,paddle3:b18,paddle4:b19,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_Steam_0F0D_01AB) {
    .name = "Horipad Steam (0F0D:01AB)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x01AB} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc2:b2,paddle1:b19,paddle2:b18,paddle3:b15,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Horipad_Switch) { "Horipad Switch", HostProtocol::Xbox360, { {0x0F0D, 0x00DC} } };

HOST_CONTROLLER(RX_Gamepad) {
    .name = "RX Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00AD} },
    .mapping =
        "a:b0,b:b4,x:b2,y:b1,leftshoulder:b3,rightshoulder:b6,"
        "back:b11,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(TAC_GEAR) {
    .name = "TAC GEAR",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x007B} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
