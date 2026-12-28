#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Aplay_Controller) { "Aplay Controller", HostProtocol::Xbox360, { {0x24C6, 0xFAFA}, {0x24C6, 0xFAFB} } };

HOST_CONTROLLER(BDA_MOGA_XP5_X_Plus_24C6_891A) {
    .name = "BDA MOGA XP5-X Plus (24C6:891A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x891A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b12,start:b13,leftstick:b15,rightstick:b16,guide:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(BDA_MOGA_XP5_X_Plus_24C6_891B) {
    .name = "BDA MOGA XP5-X Plus (24C6:891B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x891B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(BDA_PS4_Fightpad) { "BDA PS4 Fightpad", HostProtocol::PS4, { {0x20D6, 0x792A} } };
HOST_CONTROLLER(BDA_XB1_Spectra_Pro) { "BDA XB1 Spectra Pro", HostProtocol::XboxOne, { {0x24C6, 0x592A} } };

HOST_CONTROLLER(Batarang_PlayStation_Controller) {
    .name = "Batarang PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x57E5} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(FUS1ON_Tournament_Controller) { "FUS1ON Tournament Controller", HostProtocol::Xbox360, { {0x24C6, 0x5397} } };
HOST_CONTROLLER(GPX) { "GPX", HostProtocol::Xbox360, { {0x24C6, 0x5B02} } };

HOST_CONTROLLER(Moga_2) {
    .name = "Moga 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x89E5} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Moga_Pro_20D6_0DAD) {
    .name = "Moga Pro (20D6:0DAD)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x0DAD} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Moga_Pro_20D6_6271) {
    .name = "Moga Pro (20D6:6271)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x6271} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b9,start:b6,leftstick:b7,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Moga_XP5A_Plus_24C6_892A) {
    .name = "Moga XP5A Plus (24C6:892A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x892A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b21,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Moga_XP5A_Plus_24C6_892B) {
    .name = "Moga XP5A Plus (24C6:892B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x24C6, 0x892B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(OPP_PS3_Controller) {
    .name = "OPP PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x576D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PowerA) { "PowerA", HostProtocol::Xbox360, { {0x24C6, 0x5300} } };

HOST_CONTROLLER(PowerA_Advantage_Nintendo_Switch_2_Controller) {
    .name = "PowerA Advantage Nintendo Switch 2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA720} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,misc2:b16,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PowerA_Advantage_Xbox_Series_Controller) { "PowerA Advantage Xbox Series Controller", HostProtocol::XboxOne, { {0x20D6, 0x4005} } };
HOST_CONTROLLER(PowerA_Batarang) { "PowerA Batarang", HostProtocol::Xbox360, { {0x15E4, 0x3F10} } };

HOST_CONTROLLER(PowerA_Core_Controller) {
    .name = "PowerA Core Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA711} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_FUSION_Controller) { "PowerA FUSION Controller", HostProtocol::XboxOne, { {0x24C6, 0x561A} } };
HOST_CONTROLLER(PowerA_FUSION_Pro_Controller) { "PowerA FUSION Pro Controller", HostProtocol::XboxOne, { {0x24C6, 0x551A}, {0x24C6, 0x591A} } };
HOST_CONTROLLER(PowerA_Fusion_Fight_Pad) { "PowerA Fusion Fight Pad", HostProtocol::XboxOne, { {0x24C6, 0x791A} } };

HOST_CONTROLLER(PowerA_Fusion_Nintendo_Switch_Arcade_Stick) {
    .name = "PowerA Fusion Nintendo Switch Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x62DD, 0xA715} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Fusion_Nintendo_Switch_Fight_Pad) {
    .name = "PowerA Fusion Nintendo Switch Fight Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA712} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Fusion_Pro_2_Controller) { "PowerA Fusion Pro 2 Controller", HostProtocol::XboxOne, { {0x20D6, 0x4001} } };

HOST_CONTROLLER(PowerA_Fusion_Pro_Nintendo_Switch_Controller) {
    .name = "PowerA Fusion Pro Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x62DD, 0xA716} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Fusion_Wireless_Arcade_Stick) { "PowerA Fusion Wireless Arcade Stick", HostProtocol::HID, { {0x20D6, 0xA715} } };
HOST_CONTROLLER(PowerA_MOGA_XP_Ultra_Controller_Xbox_Series_X_style) { "PowerA MOGA XP-Ultra Controller (Xbox Series X style)", HostProtocol::XboxOne, { {0x20D6, 0x890B} } };
HOST_CONTROLLER(PowerA_Mini_Pro_Elite) { "PowerA Mini Pro Elite", HostProtocol::Xbox360, { {0x15E4, 0x3F00} } };

HOST_CONTROLLER(PowerA_Nintendo_Switch_Controller) {
    .name = "PowerA Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA713} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Nintendo_Switch_Fusion_Pro_Controller) { "PowerA Nintendo Switch Fusion Pro Controller", HostProtocol::HID, { {0x20D6, 0xA716} } };
HOST_CONTROLLER(PowerA_Nintendo_Switch_Nano_Wired_Controller) { "PowerA Nintendo Switch Nano Wired Controller", HostProtocol::HID, { {0x20D6, 0xA718} } };

HOST_CONTROLLER(PowerA_OPS_Controller) {
    .name = "PowerA OPS Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x4026} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(PowerA_OPS_Pro_Controller) {
    .name = "PowerA OPS Pro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x4033} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(PowerA_PS3_Controller) {
    .name = "PowerA PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0662, 0x70D5} },
    .mapping =
        "a:b2,b:b1,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PowerA_Pro_Ex) {
    .name = "PowerA Pro Ex",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xCA6D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Spectra_Nintendo_Switch_Controller) {
    .name = "PowerA Spectra Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA714} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PowerA_Xbox_360_Controller) { "PowerA Xbox 360 Controller", HostProtocol::Xbox360, { {0x24C6, 0xFAFF} } };
HOST_CONTROLLER(PowerA_Xbox_360_Pro_EX_Controller) { "PowerA Xbox 360 Pro EX Controller", HostProtocol::Xbox360, { {0x24C6, 0x530A} } };
HOST_CONTROLLER(PowerA_Xbox_Airflo_wired_Controller) { "PowerA Xbox Airflo wired Controller", HostProtocol::Xbox360, { {0x15E4, 0x3F0A}, {0x24C6, 0x5303} } };
HOST_CONTROLLER(PowerA_Xbox_One_Controller) { "PowerA Xbox One Controller", HostProtocol::XboxOne, { {0x20D6, 0x2002}, {0x20D6, 0x2802}, {0x24C6, 0x543A}, {0x24C6, 0x581A} } };
HOST_CONTROLLER(PowerA_Xbox_One_Mini_Controller) { "PowerA Xbox One Mini Controller", HostProtocol::XboxOne, { {0x24C6, 0x541A} } };
HOST_CONTROLLER(PowerA_Xbox_One_Spectra) { "PowerA Xbox One Spectra", HostProtocol::XboxOne, { {0x24C6, 0x542A} } };
HOST_CONTROLLER(PowerA_Xbox_One_Spectra_Infinity) { "PowerA Xbox One Spectra Infinity", HostProtocol::XboxOne, { {0x20D6, 0x4002} } };
HOST_CONTROLLER(PowerA_Xbox_Series_Controller) { "PowerA Xbox Series Controller", HostProtocol::XboxOne, { {0x20D6, 0x2005}, {0x20D6, 0x200B}, {0x20D6, 0x200F}, {0x20D6, 0x2065} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_Cuphead_EnWired_Controller_Mugman) { "PowerA Xbox Series X Cuphead EnWired Controller - Mugman", HostProtocol::XboxOne, { {0x20D6, 0x2012} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Arc_Lightning) { "PowerA Xbox Series X EnWired Controller Arc Lightning", HostProtocol::XboxOne, { {0x20D6, 0x2018} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Arctic_Camo) { "PowerA Xbox Series X EnWired Controller - Arctic Camo", HostProtocol::XboxOne, { {0x20D6, 0x2017} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Black_Inline) { "PowerA Xbox Series X EnWired Controller - Black Inline", HostProtocol::XboxOne, { {0x20D6, 0x2001} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Blue_Hint) { "PowerA Xbox Series X EnWired Controller - Blue Hint", HostProtocol::XboxOne, { {0x20D6, 0x2015} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Blue_inline) { "PowerA Xbox Series X EnWired Controller Blue inline", HostProtocol::XboxOne, { {0x20D6, 0x200A} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Camo_Metallic_Blue) { "PowerA Xbox Series X EnWired Controller Camo Metallic Blue", HostProtocol::XboxOne, { {0x20D6, 0x200C} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Green_Hint) { "PowerA Xbox Series X EnWired Controller - Green Hint", HostProtocol::XboxOne, { {0x20D6, 0x2016} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Green_Inline) { "PowerA Xbox Series X EnWired Controller Green Inline", HostProtocol::XboxOne, { {0x20D6, 0x2003} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Midnight_Blue) { "PowerA Xbox Series X EnWired Controller Midnight Blue", HostProtocol::XboxOne, { {0x20D6, 0x200E} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Nebula) { "PowerA Xbox Series X EnWired Controller Nebula", HostProtocol::XboxOne, { {0x20D6, 0x201A} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Pink_inline) { "PowerA Xbox Series X EnWired Controller Pink inline", HostProtocol::XboxOne, { {0x20D6, 0x2004} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Red_inline) { "PowerA Xbox Series X EnWired Controller Red inline", HostProtocol::XboxOne, { {0x20D6, 0x2009} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Royal_Purple) { "PowerA Xbox Series X EnWired Controller Royal Purple", HostProtocol::XboxOne, { {0x20D6, 0x2019} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Seafoam_Fade) { "PowerA Xbox Series X EnWired Controller Seafoam Fade", HostProtocol::XboxOne, { {0x20D6, 0x200D} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Metallic_Ice) { "PowerA Xbox Series X EnWired - Metallic Ice", HostProtocol::XboxOne, { {0x20D6, 0x2011} } };
HOST_CONTROLLER(PowerA_Xbox_Series_X_Wired_Controller_Core_White) { "PowerA Xbox Series X Wired Controller Core - White", HostProtocol::XboxOne, { {0x20D6, 0x2006} } };

HOST_CONTROLLER(Pro_Elite_PS3_Controller) {
    .name = "Pro Elite PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x5795} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Pro_Ex_Mini) { "Pro Ex Mini", HostProtocol::Xbox360, { {0x24C6, 0x531A} } };

HOST_CONTROLLER(Pro_Ex_mini_PS3_Controller) {
    .name = "Pro Ex mini PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x319F}, {0x20D6, 0x57C7} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Tournament_PS3_Controller) {
    .name = "Tournament PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x0060} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
