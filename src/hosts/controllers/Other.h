#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(3dRudder_Foot_Motion_Controller) {
    .name = "3dRudder Foot Motion Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DFA, 0x0001} },
    .mapping =
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(4Play_Adapter) {
    .name = "4Play Adapter",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x16D0, 0x0A60},
        {0x16D0, 0x0D04},
        {0x16D0, 0x0D05},
        {0x16D0, 0x0D06},
        {0x16D0, 0x0D07},
    },
    .mapping =
        "a:b1,b:b3,x:b0,y:b2,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b4,start:b5,leftstick:b14,rightstick:b15,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(ASCII_Seamic_Controller) {
    .name = "ASCII Seamic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B49, 0x0644} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Acrux) {
    .name = "Acrux",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5503} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Acteck_AGJ_3200) {
    .name = "Acteck AGJ 3200",
    .protocol = HostProtocol::HID,
    .ids = { {0x19FA, 0xFFF0} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Akishop_Customs_PS360_Fightstick) {
    .name = "Akishop Customs PS360 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0010, 0x0082} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b12,start:b9,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Alienware_Dual_Compatible_PlayStation_Controller) {
    .name = "Alienware Dual Compatible PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x187C, 0x0600} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Aquaplus_Piece) {
    .name = "Aquaplus Piece",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E19, 0x1001} },
    .mapping =
        "a:b1,b:b0,"
        "back:b3,start:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(AtGames_Legends_Gamer_Pro) {
    .name = "AtGames Legends Gamer Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0838, 0x8918} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b13,rightshoulder:b5,lefttrigger:b14,righttrigger:b7,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Austgame_GameCube_Adapter) {
    .name = "Austgame GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x05E3, 0x0681} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,rightshoulder:b4,lefttrigger:+a4,righttrigger:-a4,"
        "start:b7,misc3:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Austgame_Twin_Pad) {
    .name = "Austgame Twin Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05E3, 0x0732} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Belkin_Nostromo_N40) {
    .name = "Belkin Nostromo N40",
    .protocol = HostProtocol::HID,
    .ids = { {0x050D, 0x0802} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Belkin_Nostromo_N45) {
    .name = "Belkin Nostromo N45",
    .protocol = HostProtocol::HID,
    .ids = { {0x050D, 0x0803} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b10,leftstick:b12,rightstick:b11,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(CRKD_Guitar) { "CRKD Guitar", HostProtocol::Xbox360, { {0x0351, 0x1000}, {0x0351, 0x2000}, {0x3651, 0x1000}, {0x3651, 0x6000} } };

HOST_CONTROLLER(Capcom_Home_Arcade_Controller) {
    .name = "Capcom Home Arcade Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C5A, 0x0024}, {0x1C5B, 0x0024}, {0x1C5B, 0x0025} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b2,rightshoulder:b5,"
        "back:b7,start:b6,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Cideko_AK08b) {
    .name = "Cideko AK08b",
    .protocol = HostProtocol::HID,
    .ids = { {0x20E8, 0x5860} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Cobra) { "Cobra", HostProtocol::PS4, { {0x7545, 0x0104} } };

HOST_CONTROLLER(Competition_Pro) {
    .name = "Competition Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x040B, 0x6533} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(CoreOrbits_GamerPad) {
    .name = "CoreOrbits GamerPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D50, 0x619E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a4,righttrigger:a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b10,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Cosmic_Byte_Ares_Controller) {
    .name = "Cosmic Byte Ares Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2563, 0x057A} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Cyber_Gadget_GameCube_Controller) {
    .name = "Cyber Gadget GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0926, 0x8888} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,rightshoulder:b6,lefttrigger:a4,righttrigger:a5,"
        "start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3~",
};

HOST_CONTROLLER(DA_Leader) {
    .name = "DA Leader",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F8, 0xA300} },
    .mapping =
        "a:b7,b:b6,x:b4,y:b5,leftshoulder:b0,rightshoulder:b2,lefttrigger:b1,righttrigger:b3,"
        "back:b10,start:b12,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Datel_Arcade_Joystick) {
    .name = "Datel Arcade Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C1A, 0x0100} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Defender_Game_Racer_X7) {
    .name = "Defender Game Racer X7",
    .protocol = HostProtocol::HID,
    .ids = { {0x1345, 0x3008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(DualForce) {
    .name = "DualForce",
    .protocol = HostProtocol::HID,
    .ids = { {0x11FF, 0x3331} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Dual_Box_Wii_Classic_Adapter) {
    .name = "Dual Box Wii Classic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D79, 0x0301} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,guide:b10,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Dual_Plus_PlayStation_Adapter) {
    .name = "Dual Plus PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A15, 0x2262} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Dual_USB_Vibration_Joystick) {
    .name = "Dual USB Vibration Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xE002} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(EMS_Production_PS2_Adapter) {
    .name = "EMS Production PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B43, 0x0003} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(EMS_TrioLinker_Plus_II) {
    .name = "EMS TrioLinker Plus II",
    .protocol = HostProtocol::HID,
    .ids = { {0x2006, 0x0118} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(EXEQ_RF_Gamepad) {
    .name = "EXEQ RF Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0801} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,leftstick:b8,rightstick:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Easy_Grip) {
    .name = "Easy Grip",
    .protocol = HostProtocol::HID,
    .ids = { {0x04FC, 0x5002} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Essential) {
    .name = "Essential",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C10, 0x1C18} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b4,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a0,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(FC30_Pro) {
    .name = "FC30 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x1002, 0x9000} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(FC801) {
    .name = "FC801",
    .protocol = HostProtocol::HID,
    .ids = { {0x0411, 0x00C6} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(FF_GP1) {
    .name = "FF GP1",
    .protocol = HostProtocol::HID,
    .ids = { {0x2185, 0x0102} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Final_Fantasy_XIV_Online_Controller) {
    .name = "Final Fantasy XIV Online Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2185, 0x0000} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Firestorm) {
    .name = "Firestorm",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F8, 0xA301} },
    .mapping =
        "a:b9,b:b7,x:b8,y:b4,leftshoulder:b0,rightshoulder:b2,lefttrigger:b1,righttrigger:b3,"
        "start:b12,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Firestorm_2) {
    .name = "Firestorm 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x9903} },
    .mapping =
        "a:b2,b:b4,x:b3,y:b5,leftshoulder:b6,rightshoulder:b8,lefttrigger:b7,righttrigger:b9,"
        "back:b11,start:b1,leftstick:b10,rightstick:b0,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Firestorm_D3) {
    .name = "Firestorm D3",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0213} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(GP2040_CE_SInput_Mode) { "GP2040-CE SInput Mode", HostProtocol::SInput, { {0x2E8A, 0x10C6} } };

HOST_CONTROLLER(GT2a) {
    .name = "GT2a",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x056B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Game_VIB_Joystick) {
    .name = "Game VIB Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0xF766, 0x0001} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Gamester) { "Gamester", HostProtocol::XboxOriginal, { {0x0E4C, 0x3510} } };

HOST_CONTROLLER(Gametel_GT004_01) {
    .name = "Gametel GT004 01",
    .protocol = HostProtocol::HID,
    .ids = { {0x25B6, 0x0001} },
    .mapping =
        "a:b3,b:b0,x:b1,y:b2,leftshoulder:b4,rightshoulder:b5,"
        "start:b7,"
        "dpup:b11,dpdown:b10,dpleft:b9,dpright:b8",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_Controller) { "Generic Controller", HostProtocol::HID, { {0x1345, 0x6005} } };

HOST_CONTROLLER(Generic_GameCube_Controller_0926_2526) {
    .name = "Generic GameCube Controller (0926:2526)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0926, 0x2526} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,lefttrigger:a4,righttrigger:a5,"
        "start:b7,guide:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_GameCube_Controller_0B43_0005) {
    .name = "Generic GameCube Controller (0B43:0005)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B43, 0x0005} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,rightshoulder:b6,lefttrigger:a4,righttrigger:a3,"
        "start:b7,"
        "dpup:b11,dpdown:b10,dpleft:b8,dpright:b9,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_Mega_Drive_Controller) {
    .name = "Generic Mega Drive Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x16C0, 0x0A99} },
    .mapping =
        "a:b0,b:b1,righttrigger:b2,"
        "start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_Original_Xbox_Controller) { "Generic Original Xbox Controller", HostProtocol::XboxOriginal, { {0x062A, 0x0020} } };

HOST_CONTROLLER(Generic_PS2_Controller_0D9D_3013) {
    .name = "Generic PS2 Controller (0D9D:3013)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0D9D, 0x3013} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_PS2_Controller_11FF_3341) {
    .name = "Generic PS2 Controller (11FF:3341)",
    .protocol = HostProtocol::HID,
    .ids = { {0x11FF, 0x3341} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Generic_PS3_Controller_0A12_0001) {
    .name = "Generic PS3 Controller (0A12:0001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0A12, 0x0001} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_PS3_Controller_8888_0408) {
    .name = "Generic PS3 Controller (8888:0408)",
    .protocol = HostProtocol::HID,
    .ids = { {0x8888, 0x0408} },
    .mapping =
        "a:b14,b:b13,x:b15,y:b12,leftshoulder:b10,rightshoulder:b11,lefttrigger:b8,righttrigger:b9,"
        "back:b0,start:b3,leftstick:b1,rightstick:b2,guide:b16,"
        "dpup:b4,dpdown:b6,dpleft:b7,dpright:b5,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_PS4_Controller) {
    .name = "Generic PS4 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E12, 0x0C12}, {0x0E16, 0x0C12}, {0x1E1A, 0x0C12} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_SNES_Controller_0314_1809) {
    .name = "Generic SNES Controller (0314:1809)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0314, 0x1809} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_SNES_Controller_1292_5346) {
    .name = "Generic SNES Controller (1292:5346)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x5346} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_SNES_Controller_1781_0A96) {
    .name = "Generic SNES Controller (1781:0A96)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A96} },
    .mapping =
        "a:b4,b:b0,x:b5,y:b1,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_SNES_Controller_1781_0A9D) {
    .name = "Generic SNES Controller (1781:0A9D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A9D}, {0x288B, 0x0003} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_Sega_Saturn) {
    .name = "Generic Sega Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x057E} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,leftshoulder:b8,rightshoulder:b9,lefttrigger:a5,righttrigger:a4,"
        "start:b13,"
        "dpup:b17,dpdown:b16,dpleft:b15,dpright:b14,"
        "leftx:a0,lefty:a2",
};

HOST_CONTROLLER(Generic_Super_Famicom_Controller) {
    .name = "Generic Super Famicom Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x081F, 0xE401} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Generic_USB_Controller_040B_6530) {
    .name = "Generic USB Controller (040B:6530)",
    .protocol = HostProtocol::HID,
    .ids = { {0x040B, 0x6530} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_USB_Controller_12BD_D012) {
    .name = "Generic USB Controller (12BD:D012)",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD012} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_USB_Controller_1A34_0823) {
    .name = "Generic USB Controller (1A34:0823)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0823} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_USB_Controller_6666_8801) {
    .name = "Generic USB Controller (6666:8801)",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x8801} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Generic_Xbox_360_Controller) { "Generic Xbox 360 Controller", HostProtocol::Xbox360, { {0x03EB, 0xFF01}, {0x1345, 0x6006} } };

HOST_CONTROLLER(Hama_Scorpad) {
    .name = "Hama Scorpad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0203} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Havit_HV_G60) {
    .name = "Havit HV G60",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0xE101} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Honey_Bee_Xbox_360_Dance_Pad) { "Honey Bee Xbox 360 Dance Pad", HostProtocol::Xbox360, { {0x12AB, 0x0004} } };

HOST_CONTROLLER(HuiJia_GameCube_Adapter) {
    .name = "HuiJia GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0xF705} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(IMS_PCU0) {
    .name = "IMS PCU0",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0x0082} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,"
        "back:b4,start:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Impact_Black) {
    .name = "Impact Black",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0314} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(JPD_FFB) {
    .name = "JPD FFB",
    .protocol = HostProtocol::HID,
    .ids = { {0x11FF, 0x3340} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b15,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Jess_Technology_Controller) {
    .name = "Jess Technology Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x22BA, 0x1020} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Joypad_Alpha_Shock) {
    .name = "Joypad Alpha Shock",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xC003} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Joytech_JS_112) {
    .name = "Joytech JS-112",
    .protocol = HostProtocol::HID,
    .ids = { {0x018B, 0x0123} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a2,lefty:a3,rightx:a0,righty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Joytech_Neo_Se_Take2) { "Joytech Neo-Se Take2", HostProtocol::Xbox360, { {0x162E, 0xBEEF} } };

HOST_CONTROLLER(KADE) {
    .name = "KADE",
    .protocol = HostProtocol::HID,
    .ids = { {0x10C4, 0x82C0} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Keio) {
    .name = "Keio",
    .protocol = HostProtocol::HID,
    .ids = { {0x8282, 0x8001} },
    .mapping =
        "a:b4,b:b5,x:b0,y:b1,leftshoulder:b2,rightshoulder:b6,lefttrigger:b3,righttrigger:b7,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(KidzPlay_Adventure_PlayStation_Controller) {
    .name = "KidzPlay Adventure PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0xACC4, 0x801C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(LeadJoy_Xeno_Plus) {
    .name = "LeadJoy Xeno Plus",
    .protocol = HostProtocol::HID,
    .ids = { {0x4131, 0x3519} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:+a2,righttrigger:+a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b10,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a4",
};

HOST_CONTROLLER(Leadership) {
    .name = "Leadership",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xE001} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(M64_Pro_Controller) {
    .name = "M64 Pro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x374E, 0x0111} },
    .mapping =
        "a:b0,x:b1,leftshoulder:b3,rightshoulder:b4,lefttrigger:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b8,-rightx:b7,+righty:b6,-righty:b5",
};

HOST_CONTROLLER(Macally) {
    .name = "Macally",
    .protocol = HostProtocol::HID,
    .ids = { {0x2222, 0x0060} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b33,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b7,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Matricom) {
    .name = "Matricom",
    .protocol = HostProtocol::HID,
    .ids = { {0x062A, 0x2410} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mega_World_Logic_3_Controller) {
    .name = "Mega World Logic 3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x004F} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Microntek_Joystick) {
    .name = "Microntek Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0078, 0x0006} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Mobapad_Chitu_HD_1949_0409) {
    .name = "Mobapad Chitu HD (1949:0409)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1949, 0x0409} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mobapad_Chitu_HD_2345_E015) {
    .name = "Mobapad Chitu HD (2345:E015)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2345, 0xE015} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mocute_M053) {
    .name = "Mocute M053",
    .protocol = HostProtocol::HID,
    .ids = { {0xFFFF, 0x0000} },
    .mapping =
        "a:b3,b:b2,x:b1,y:b0,leftshoulder:b11,rightshoulder:b10,lefttrigger:b5,righttrigger:b4,"
        "back:b9,start:b8,leftstick:b7,rightstick:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mortal_Kombat_Klassic_FightStick) { "Mortal Kombat Klassic FightStick", HostProtocol::Xbox360, { {0x12AB, 0x0303} } };

HOST_CONTROLLER(N64_Adaptoid) {
    .name = "N64 Adaptoid",
    .protocol = HostProtocol::HID,
    .ids = { {0x06F7, 0x0001} },
    .mapping =
        "a:b0,b:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b9,"
        "start:b8,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,+rightx:b2,-rightx:b4,+righty:b1,-righty:b5",
};

HOST_CONTROLLER(NES_Adapter) {
    .name = "NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x464B} },
    .mapping =
        "a:b1,b:b0,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(NES_Controller_0F00_0001) {
    .name = "NES Controller (0F00:0001)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F00, 0x0001} },
    .mapping =
        "a:b1,b:b0,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(NES_Controller_1292_4643) {
    .name = "NES Controller (1292:4643)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4643} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(NEXT_SNES_Controller) {
    .name = "NEXT SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0xE501} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,righttrigger:b6,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(NGDS) {
    .name = "NGDS",
    .protocol = HostProtocol::HID,
    .ids = { {0x2015, 0x8201} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(NVIDIA_Controller) {
    .name = "NVIDIA Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0955, 0x7214} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b17,start:b6,leftstick:b7,rightstick:b8,guide:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(NeGcon_Adapter) {
    .name = "NeGcon Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x03EB, 0x0000} },
    .mapping =
        "a:a2,b:b13,x:a3,y:b12,lefttrigger:a4,righttrigger:b11,"
        "start:b3,"
        "dpup:b4,dpdown:b6,dpleft:b7,dpright:b5,"
        "leftx:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Nebular) {
    .name = "Nebular",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xC001} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(NeoGeo_PS3_Controller) {
    .name = "NeoGeo PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x1F4F, 0x0008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(NeoGeo_X_Arcade_Stick) {
    .name = "NeoGeo X Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4E47} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(OUYA_Controller) {
    .name = "OUYA Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2836, 0x0001} },
    .mapping =
        "a:b0,b:b3,x:b1,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:a2,righttrigger:a5,"
        "leftstick:b6,rightstick:b7,guide:b14,"
        "dpup:b8,dpdown:b9,dpleft:b10,dpright:b11,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Onlive_Controller) {
    .name = "Onlive Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2378, 0x100A} },
    .mapping =
        "a:b15,b:b14,x:b13,y:b12,leftshoulder:b11,rightshoulder:b10,lefttrigger:a2,righttrigger:a5,"
        "back:b7,start:b6,leftstick:b9,rightstick:b8,guide:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(OrangeFox86_DreamPicoPort) {
    .name = "OrangeFox86 DreamPicoPort",
    .protocol = HostProtocol::HID,
    .ids = { {0x1209, 0x2F07} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,lefttrigger:a2,righttrigger:a5,"
        "start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(PS_to_USB_convert_cable) {
    .name = "PS to USB convert cable",
    .protocol = HostProtocol::HID,
    .ids = { {0x05E3, 0x0596} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PXN_V900) { "PXN V900", HostProtocol::Xbox360, { {0x11FF, 0x0511} } };

HOST_CONTROLLER(PlayStation_Adapter) {
    .name = "PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0x0003} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a3",
};

HOST_CONTROLLER(PlayStation_Controller) {
    .name = "PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x0667} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Power_Gig_Drums) { "Power Gig Drums", HostProtocol::Xbox360, { {0x2068, 0x0002} } };
HOST_CONTROLLER(Power_Gig_Guitar) { "Power Gig Guitar", HostProtocol::Xbox360, { {0x2068, 0x0001} } };

HOST_CONTROLLER(R1_Mobile_Controller) {
    .name = "R1 Mobile Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x248A, 0x8266} },
    .mapping =
        "a:b3,b:b1,x:b4,y:b0,"
        "back:b7,start:b6,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(RadioShack) {
    .name = "RadioShack",
    .protocol = HostProtocol::HID,
    .ids = { {0x6708, 0x2666} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Ramox_FPS_Controller) {
    .name = "Ramox FPS Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x11FF, 0x3347} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(RetroPad) {
    .name = "RetroPad",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x0003} },
    .mapping =
        "a:b1,b:b5,x:b0,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(RetroUSB_N64_RetroPort) {
    .name = "RetroUSB N64 RetroPort",
    .protocol = HostProtocol::HID,
    .ids = { {0x1234, 0x0004} },
    .mapping =
        "a:b7,b:b6,leftshoulder:b13,rightshoulder:b12,lefttrigger:b5,"
        "start:b4,"
        "dpup:b3,dpdown:b2,dpleft:b1,dpright:b0,"
        "leftx:a0,lefty:a1,+rightx:b8,-rightx:b9,+righty:b10,-righty:b11",
};

HOST_CONTROLLER(Retro_Bit_Sega_Genesis_Adapter) {
    .name = "Retro Bit Sega Genesis Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1292, 0x4745} },
    .mapping =
        "a:b0,b:b2,x:b6,y:b8,rightshoulder:b10,lefttrigger:b14,righttrigger:b4,"
        "start:b12,"
        "dpup:-a2,dpdown:+a2,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Retrode_Adapter) {
    .name = "Retrode Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0403, 0x97C1} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Retrolink_Sega_Saturn_Classic_Controller) {
    .name = "Retrolink Sega Saturn Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD013} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b5,rightshoulder:b2,lefttrigger:b6,righttrigger:b7,"
        "start:b8,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Retronic_Adapter) {
    .name = "Retronic Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x1781, 0x0A99} },
    .mapping =
        "a:b0,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(SFC30_Joystick) {
    .name = "SFC30 Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1235, 0xAB21} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(SFX) {
    .name = "SFX",
    .protocol = HostProtocol::HID,
    .ids = { {0x073B, 0xA104} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b6,rightshoulder:b9,lefttrigger:b4,righttrigger:b5,"
        "back:b7,start:b8,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(SZMY_POWER_PC_Gamepad) {
    .name = "SZMY-POWER PC Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x7545, 0x1122} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Samsung_EIGP20) {
    .name = "Samsung EIGP20",
    .protocol = HostProtocol::HID,
    .ids = { {0x04E8, 0xA000} },
    .mapping =
        "a:b1,b:b3,x:b7,y:b9,leftshoulder:b11,rightshoulder:b12,"
        "back:b15,start:b16,guide:b20,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a3,rightx:a4,righty:a5",
};

HOST_CONTROLLER(Shogun_Bros_Chameleon_X1) {
    .name = "Shogun Bros Chameleon X1",
    .protocol = HostProtocol::HID,
    .ids = { {0x21F8, 0x0019} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(SnakeByte_4S_PS4_Controller) {
    .name = "SnakeByte 4S PS4 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C12, 0x1E1C} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Snakebyte_Xbox_Series_Controller) { "Snakebyte Xbox Series Controller", HostProtocol::XboxOne, { {0x294B, 0x3004} } };

HOST_CONTROLLER(Super_Joy_Box_5_Pro) {
    .name = "Super Joy Box 5 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x8804} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Super_Racer) {
    .name = "Super Racer",
    .protocol = HostProtocol::HID,
    .ids = { {0x1234, 0x0013} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b5,rightshoulder:b4,lefttrigger:b6,righttrigger:b7,"
        "back:b8,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Super_RetroPort) {
    .name = "Super RetroPort",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x00F1} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b5,rightshoulder:b7,"
        "back:b4,start:b6,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(TE_Kitty) {
    .name = "TE Kitty",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0xA001} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(TGZ_Controller_0079_0126) {
    .name = "TGZ Controller (0079:0126)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0126} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(TGZ_Controller_0079_181C) {
    .name = "TGZ Controller (0079:181C)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x181C} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(THEC64_Joystick) {
    .name = "THEC64 Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C59, 0x0024} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a4",
};

HOST_CONTROLLER(THEGamepad) {
    .name = "THEGamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C59, 0x0026} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Taito_Egret_II_Mini_Control_Panel) {
    .name = "Taito Egret II Mini Control Panel",
    .protocol = HostProtocol::HID,
    .ids = { {0x0AE4, 0x0703} },
    .mapping =
        "a:b4,b:b2,x:b8,y:b3,rightshoulder:b0,righttrigger:b1,"
        "back:b6,start:b7,guide:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Taito_Egret_II_Mini_Controller) {
    .name = "Taito Egret II Mini Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0AE4, 0x0702} },
    .mapping =
        "a:b4,b:b2,x:b8,y:b3,rightshoulder:b0,righttrigger:b1,"
        "back:b6,start:b7,guide:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Team_5) {
    .name = "Team 5",
    .protocol = HostProtocol::HID,
    .ids = { {0x19FA, 0x0607} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Techmobility_Impact) {
    .name = "Techmobility Impact",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0315} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Techmobility_X6_38V) {
    .name = "Techmobility X6-38V",
    .protocol = HostProtocol::HID,
    .ids = { {0x07B5, 0x0312} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Technology_Innovation_PS2_Adapter) {
    .name = "Technology Innovation PS2 Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x22BA, 0x0107} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(Technosaurus_Magic_Gamepad) {
    .name = "Technosaurus Magic Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x00E0, 0x410E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:+a2,righttrigger:+a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Tencent_Xianyou_Gamepad) {
    .name = "Tencent Xianyou Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C6, 0x0010} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(ThundeRobot_G30) {
    .name = "ThundeRobot G30",
    .protocol = HostProtocol::HID,
    .ids = { {0x1001, 0x0002} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(TigerGame_PlayStation_Adapter) {
    .name = "TigerGame PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x8802} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Tronsmart) {
    .name = "Tronsmart",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x5500} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(TwinShock_PS2_Controller) {
    .name = "TwinShock PS2 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D9, 0x0002} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Twin_Shock) {
    .name = "Twin Shock",
    .protocol = HostProtocol::HID,
    .ids = { {0x1241, 0x5004} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Twin_USB_Joystick) {
    .name = "Twin USB Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0x0001} },
    .mapping =
        "a:b4,b:b2,x:b6,y:b0,leftshoulder:b12,rightshoulder:b14,lefttrigger:b8,righttrigger:b10,"
        "back:b16,start:b18,leftstick:b20,rightstick:b22,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a2,rightx:a6,righty:a4",
};

HOST_CONTROLLER(Uniplay_U6) {
    .name = "Uniplay U6",
    .protocol = HostProtocol::HID,
    .ids = { {0x1915, 0x7856} },
    .mapping =
        "a:b3,b:b6,x:b11,y:b13,leftshoulder:b17,rightshoulder:b19,lefttrigger:b21,righttrigger:b23,"
        "back:b25,start:b27,leftstick:b31,rightstick:b33,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a3,rightx:a4,righty:a5",
};

HOST_CONTROLLER(V5_Game_Pad) {
    .name = "V5 Game Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x2888, 0x0503} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Venom_Arcade_Joystick_HID) {
    .name = "Venom Arcade Joystick (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x181A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Venom_Arcade_Joystick_PS4) { "Venom Arcade Joystick (PS4)", HostProtocol::PS4, { {0x0079, 0x181B} } };

HOST_CONTROLLER(Void_Genesis) {
    .name = "Void Genesis",
    .protocol = HostProtocol::HID,
    .ids = { {0x38D2, 0x1010}, {0x38D2, 0x1012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b2,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b16,start:b19,leftstick:b9,rightstick:b10,guide:b6,misc1:b18,misc2:b21,misc3:b20,paddle1:b22,paddle2:b15,paddle3:b23,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Wooting_Two) { "Wooting Two", HostProtocol::Xbox360, { {0x03EB, 0xFF02} } };

HOST_CONTROLLER(Xeox) {
    .name = "Xeox",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0806} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Xeox_SL6556BK) {
    .name = "Xeox SL6556BK",
    .protocol = HostProtocol::HID,
    .ids = { {0x0C45, 0x4320} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(XinMo_Dual_Arcade) {
    .name = "XinMo Dual Arcade",
    .protocol = HostProtocol::HID,
    .ids = { {0x16C0, 0x05E1} },
    .mapping =
        "a:b2,b:b4,x:b0,y:b6,rightshoulder:b8,righttrigger:b10,"
        "back:b18,start:b16,"
        "dpup:-a2,dpdown:+a2,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Yawman_Arrow) {
    .name = "Yawman Arrow",
    .protocol = HostProtocol::HID,
    .ids = { {0x362C, 0x0001} },
    .mapping =
        "a:b4,b:b5,x:b1,y:b2,leftshoulder:b10,rightshoulder:b8,lefttrigger:-a4,righttrigger:+a4,"
        "back:b6,start:b3,leftstick:b0,rightstick:b9,paddle1:b11,paddle2:b12,"
        "dpup:b13,dpdown:b15,dpleft:b14,dpright:b16,"
        "leftx:a0,lefty:a1,+rightx:h0.2,-rightx:h0.8,+righty:h0.4,-righty:h0.1",
    .windowsAxes = true,
};

HOST_CONTROLLER(ZENAIM_Arcade_Controller) {
    .name = "ZENAIM Arcade Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x3507, 0x0004} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(iDroidCon) {
    .name = "iDroidCon",
    .protocol = HostProtocol::HID,
    .ids = { {0x0A5C, 0x8502} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b6,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(iDroidCon_Controller) {
    .name = "iDroidCon Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x6469, 0x6469} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(iGUGU_Gamecore) {
    .name = "iGUGU Gamecore",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D51, 0x3002} },
    .mapping =
        "leftshoulder:b1,rightshoulder:b0,lefttrigger:b3,righttrigger:b2,"
        "leftstick:b4,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(uRage_Gamepad) {
    .name = "uRage Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1C10, 0x1C17} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};
