#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BB_070) { "BB 070", HostProtocol::Xbox360, { {0x1BAD, 0xF901} } };
HOST_CONTROLLER(Cyborg) { "Cyborg", HostProtocol::Xbox360, { {0x0738, 0xCB02} } };
HOST_CONTROLLER(Harmonix_Rock_Band_1_Guitar) { "Harmonix Rock Band 1 Guitar", HostProtocol::Xbox360, { {0x1BAD, 0x0002} } };
HOST_CONTROLLER(Harmonix_Rock_Band_Drumkit) { "Harmonix Rock Band Drumkit", HostProtocol::Xbox360, { {0x1BAD, 0x0003} } };
HOST_CONTROLLER(Horipad_EXT2) { "Horipad EXT2", HostProtocol::Xbox360, { {0x1BAD, 0xF501} } };
HOST_CONTROLLER(ION_Drum_Rocker) { "ION Drum Rocker", HostProtocol::Xbox360, { {0x1BAD, 0x0130} } };
HOST_CONTROLLER(Lynx) { "Lynx", HostProtocol::Xbox360, { {0x0738, 0x4556} } };
HOST_CONTROLLER(MLG_Fightstick_TE) { "MLG Fightstick TE", HostProtocol::Xbox360, { {0x1BAD, 0xF03E} } };

HOST_CONTROLLER(MLG_PS3_Controller) {
    .name = "MLG PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x8263} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_Alpha_PS3_Fightstick) {
    .name = "Mad Catz Alpha PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3180} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_Arcade_TES_PS3_Fightstick) {
    .name = "Mad Catz Arcade TES PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3285} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Mad_Catz_Arcade_TES_Plus_PS3_Fightstick) {
    .name = "Mad Catz Arcade TES Plus PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x8838} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_Beat_Pad) { "Mad Catz Beat Pad", HostProtocol::Xbox360, { {0x0738, 0x4740} } };
HOST_CONTROLLER(Mad_Catz_Brawlstick_for_Xbox_360) { "Mad Catz Brawlstick for Xbox 360", HostProtocol::Xbox360, { {0x1BAD, 0xF019} } };

HOST_CONTROLLER(Mad_Catz_CTRLR_0738_5263) {
    .name = "Mad Catz CTRLR (0738:5263)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x5263} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_CTRLR_0738_5266) {
    .name = "Mad Catz CTRLR (0738:5266)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x5266} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_Call_Of_Duty) { "Mad Catz Call Of Duty", HostProtocol::Xbox360, { {0x1BAD, 0xF025} } };
HOST_CONTROLLER(Mad_Catz_FPS_Pro) { "Mad Catz FPS Pro", HostProtocol::Xbox360, { {0x1BAD, 0xF027} } };
HOST_CONTROLLER(Mad_Catz_FightStick_SoulCaliber) { "Mad Catz FightStick SoulCaliber", HostProtocol::Xbox360, { {0x1BAD, 0xF03F} } };
HOST_CONTROLLER(Mad_Catz_FightStick_TE2) { "Mad Catz FightStick TE2", HostProtocol::Xbox360, { {0x1BAD, 0xF080} } };
HOST_CONTROLLER(Mad_Catz_FightStick_TE2_Plus) { "Mad Catz FightStick TE2+", HostProtocol::PS4, { {0x0738, 0x8481} } };
HOST_CONTROLLER(Mad_Catz_FightStick_TES_Plus) { "Mad Catz FightStick TES+", HostProtocol::Xbox360, { {0x1BAD, 0xF042} } };
HOST_CONTROLLER(Mad_Catz_FightStick_TE_2) { "Mad Catz FightStick TE 2", HostProtocol::XboxOne, { {0x0738, 0x4A01} } };
HOST_CONTROLLER(Mad_Catz_Fightpad) { "Mad Catz Fightpad", HostProtocol::Xbox360, { {0x1BAD, 0xF028}, {0x1BAD, 0xF02E} } };

HOST_CONTROLLER(Mad_Catz_Fightpad_Pro_PS3) {
    .name = "Mad Catz Fightpad Pro (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3250} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_Fightpad_Pro_PS4) { "Mad Catz Fightpad Pro (PS4)", HostProtocol::PS4, { {0x0738, 0x8250} } };
HOST_CONTROLLER(Mad_Catz_Fightpad_TE) { "Mad Catz Fightpad TE", HostProtocol::Xbox360, { {0x1BAD, 0xF038} } };

HOST_CONTROLLER(Mad_Catz_Fightstick_TE) {
    .name = "Mad Catz Fightstick TE",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0xB738} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b8,righttrigger:b9,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_GamePad) { "Mad Catz GamePad", HostProtocol::Xbox360, { {0x1BAD, 0xFA01} } };
HOST_CONTROLLER(Mad_Catz_Gamepad2) { "Mad Catz Gamepad2", HostProtocol::Xbox360, { {0x1BAD, 0xF902} } };
HOST_CONTROLLER(Mad_Catz_Ghost_Recon_FS_GamePad) { "Mad Catz Ghost Recon FS GamePad", HostProtocol::Xbox360, { {0x1BAD, 0xF021} } };
HOST_CONTROLLER(Mad_Catz_MLG_Controller) { "Mad Catz MLG Controller", HostProtocol::Xbox360, { {0x1BAD, 0xF023} } };
HOST_CONTROLLER(Mad_Catz_MicroCon_GamePad_Pro) { "Mad Catz MicroCon GamePad Pro", HostProtocol::Xbox360, { {0x1BAD, 0xF036} } };
HOST_CONTROLLER(Mad_Catz_MicroCon_Gamepad) { "Mad Catz MicroCon Gamepad", HostProtocol::Xbox360, { {0x0738, 0x4736} } };

HOST_CONTROLLER(Mad_Catz_Micro_CTRLR) {
    .name = "Mad Catz Micro CTRLR",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x5262} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_MvC2_TE) { "Mad Catz MvC2 TE", HostProtocol::Xbox360, { {0x1BAD, 0xF039} } };
HOST_CONTROLLER(Mad_Catz_Neo_SE) { "Mad Catz Neo SE", HostProtocol::Xbox360, { {0x0738, 0xBEEF} } };
HOST_CONTROLLER(Mad_Catz_Original_Xbox_Controller) { "Mad Catz Original Xbox Controller", HostProtocol::XboxOriginal, { {0x0738, 0x4516}, {0x0738, 0x4526}, {0x0738, 0x4536} } };

HOST_CONTROLLER(Mad_Catz_PS3_Controller) {
    .name = "Mad Catz PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0xA856} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_PlayStation_Brawlpad) {
    .name = "Mad Catz PlayStation Brawlpad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3282} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_PlayStation_Fightstick) {
    .name = "Mad Catz PlayStation Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3187} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_Precision_Bass_Guitar) { "Mad Catz Precision Bass Guitar", HostProtocol::Xbox360, { {0x0738, 0x9806} } };

HOST_CONTROLLER(Mad_Catz_SFIV_PS3_Fightstick) {
    .name = "Mad Catz SFIV PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x8818} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_SFV_Arcade_Alpha_PS4_Fightstick) {
    .name = "Mad Catz SFV Arcade Alpha PS4 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x8180} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_SFxT_Fightstick_Pro) { "Mad Catz SFxT Fightstick Pro", HostProtocol::Xbox360, { {0x1BAD, 0xF03A} } };
HOST_CONTROLLER(Mad_Catz_Street_Fighter_4_Xbox_360_Fightstick) { "Mad Catz Street Fighter 4 Xbox 360 Fightstick", HostProtocol::Xbox360, { {0x0738, 0x4718} } };
HOST_CONTROLLER(Mad_Catz_Street_Fighter_IV_SE_Fighting_Stick) { "Mad Catz Street Fighter IV SE Fighting Stick", HostProtocol::Xbox360, { {0x1BAD, 0xF018} } };

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_0738_3480) {
    .name = "Mad Catz TE2 Fightstick (0738:3480)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3480} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_0738_3481) {
    .name = "Mad Catz TE2 Fightstick (0738:3481)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3481} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b7,rightshoulder:b5,lefttrigger:b6,righttrigger:b4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Mad_Catz_TE2_Fightstick_PS4) { "Mad Catz TE2 Fightstick (PS4)", HostProtocol::PS4, { {0x0738, 0x8480} } };

HOST_CONTROLLER(Mad_Catz_TES_Fightstick_PS3) {
    .name = "Mad Catz TES Fightstick (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x3384} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Mad_Catz_TES_Fightstick_PS4) { "Mad Catz TES Fightstick (PS4)", HostProtocol::PS4, { {0x0738, 0x8384} } };
HOST_CONTROLLER(Mad_Catz_Wireless_Precision_Bass_Guitar) { "Mad Catz Wireless Precision Bass Guitar", HostProtocol::Xbox360, { {0x0738, 0x02AB} } };
HOST_CONTROLLER(Mad_Catz_Wireless_Rock_Band_Guitar) { "Mad Catz Wireless Rock Band Guitar", HostProtocol::Xbox360, { {0x0738, 0x02A6} } };

HOST_CONTROLLER(Mad_Catz_Xbox_360_Controller) {
    .name = "Mad Catz Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0738, 0x4426},
        {0x0738, 0x4520},
        {0x0738, 0x4716},
        {0x0738, 0x4726},
        {0x1BAD, 0x028E},
        {0x1BAD, 0xF016},
    },
};

HOST_CONTROLLER(Mad_Catz_Xbox_360_Fightpad) { "Mad Catz Xbox 360 Fightpad", HostProtocol::Xbox360, { {0x0738, 0x4728} } };
HOST_CONTROLLER(Mad_Catz_Xbox_Controller) { "Mad Catz Xbox Controller", HostProtocol::Xbox360, { {0x0738, 0x4586} } };
HOST_CONTROLLER(Mad_Catz_Xbox_Controller_MW2) { "Mad Catz Xbox Controller - MW2", HostProtocol::Xbox360, { {0x0738, 0xB726} } };
HOST_CONTROLLER(MortalKombat_FightStick) { "MortalKombat FightStick", HostProtocol::Xbox360, { {0x1BAD, 0xF906} } };
HOST_CONTROLLER(Street_Fighter_Fightstick_TE) { "Street Fighter Fightstick TE", HostProtocol::Xbox360, { {0x0738, 0x4738} } };
HOST_CONTROLLER(Street_Fighter_IV_Arcade_Stick_TE_Chun_Li) { "Street Fighter IV Arcade Stick TE - Chun Li", HostProtocol::Xbox360, { {0x1BAD, 0xF03D} } };
HOST_CONTROLLER(Super_SFIV_FightStick_TE_S) { "Super SFIV FightStick TE S", HostProtocol::Xbox360, { {0x0738, 0xF738} } };
HOST_CONTROLLER(Tron_Xbox_360_Controller) { "Tron Xbox 360 Controller", HostProtocol::Xbox360, { {0x1BAD, 0xF903} } };
HOST_CONTROLLER(Wii_RB1_Drums) { "Wii RB1 Drums", HostProtocol::HID, { {0x1BAD, 0x0005} } };
HOST_CONTROLLER(Wii_RB1_Guitar) { "Wii RB1 Guitar", HostProtocol::HID, { {0x1BAD, 0x0004} } };
HOST_CONTROLLER(Wii_RB2_Drums) { "Wii RB2 Drums", HostProtocol::HID, { {0x1BAD, 0x3110} } };
HOST_CONTROLLER(Wii_RB2_Guitar) { "Wii RB2 Guitar", HostProtocol::HID, { {0x1BAD, 0x3010} } };
HOST_CONTROLLER(Wii_RB3_Keyboard) { "Wii RB3 Keyboard", HostProtocol::HID, { {0x1BAD, 0x3330} } };
HOST_CONTROLLER(Wii_RB3_Midi_Pro_Adapter_Drums_Mode) { "Wii RB3 Midi Pro Adapter - Drums Mode", HostProtocol::HID, { {0x1BAD, 0x3138} } };
HOST_CONTROLLER(Wii_RB3_Midi_Pro_Adapter_Keyboard_Mode) { "Wii RB3 Midi Pro Adapter - Keyboard Mode", HostProtocol::HID, { {0x1BAD, 0x3338} } };
HOST_CONTROLLER(Wii_RB3_Midi_Pro_Adapter_Mustang_Guitar_Mode) { "Wii RB3 Midi Pro Adapter - Mustang Guitar Mode", HostProtocol::HID, { {0x1BAD, 0x3438} } };
HOST_CONTROLLER(Wii_RB3_Midi_Pro_Adapter_Squire_Guitar_Mode) { "Wii RB3 Midi Pro Adapter - Squire Guitar Mode", HostProtocol::HID, { {0x1BAD, 0x3538} } };
HOST_CONTROLLER(Wii_RB3_Mustang_Guitar) { "Wii RB3 Mustang Guitar", HostProtocol::HID, { {0x1BAD, 0x3430} } };
HOST_CONTROLLER(Wii_RB3_Squire_Guitar) { "Wii RB3 Squire Guitar", HostProtocol::HID, { {0x1BAD, 0x3530} } };
