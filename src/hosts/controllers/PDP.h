#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_Deluxe_Nintendo_Switch_Controller) {
    .name = "Afterglow Deluxe Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0188} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Afterglow_Gamepad_1) { "Afterglow Gamepad 1", HostProtocol::Xbox360, { {0x24C6, 0xFAFC} } };
HOST_CONTROLLER(Afterglow_Gamepad_3) { "Afterglow Gamepad 3", HostProtocol::Xbox360, { {0x24C6, 0xFAFD} } };

HOST_CONTROLLER(Afterglow_PS3_Controller_0E6F_0111) {
    .name = "Afterglow PS3 Controller (0E6F:0111)",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x0E6F, 0x0111},
        {0x0E6F, 0x0114},
        {0x0E6F, 0x0119},
        {0x0E6F, 0x011A},
        {0x0E6F, 0x6302},
    },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Afterglow_PS3_Controller_0E6F_0214) {
    .name = "Afterglow PS3 Controller (0E6F:0214)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0214}, {0x1A34, 0x0836} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Afterglow_Xbox_Controller_Xbox_360) {
    .name = "Afterglow Xbox Controller (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0E6F, 0x0113},
        {0x0E6F, 0x0213},
        {0x0E6F, 0x0413},
        {0x0E6F, 0x1314},
        {0x12AB, 0x0301},
        {0x1BAD, 0xF900},
    },
};

HOST_CONTROLLER(Afterglow_Xbox_Controller_Xbox_One) { "Afterglow Xbox Controller (Xbox One)", HostProtocol::XboxOne, { {0x0E6F, 0x0139} } };
HOST_CONTROLLER(BF_One) { "BF One", HostProtocol::XboxOne, { {0x0E6F, 0x0164} } };

HOST_CONTROLLER(Battlefield_4_PS3_Controller) {
    .name = "Battlefield 4 PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0132} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(EA_Sports_PS3_Controller) {
    .name = "EA Sports PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0130} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Faceoff_Deluxe_Nintendo_Switch_Controller) {
    .name = "Faceoff Deluxe Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0184} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b13,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Faceoff_Deluxe_Pro_Nintendo_Switch_Controller) {
    .name = "Faceoff Deluxe Pro Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0181} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Faceoff_Pro_Nintendo_Switch_Controller) {
    .name = "Faceoff Pro Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0180} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(HSM3_Xbox_360_Dance_Pad) { "HSM3 Xbox 360 Dance Pad", HostProtocol::Xbox360, { {0x0E6F, 0x0105} } };

HOST_CONTROLLER(Injustice_PS3_Fightstick) {
    .name = "Injustice PS3 Fightstick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0124} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(PDP_Afterglow_AX_1) { "PDP Afterglow AX.1", HostProtocol::Xbox360, { {0x0E6F, 0xF900} } };
HOST_CONTROLLER(PDP_Afterglow_Gamepad_for_Xbox_360) { "PDP Afterglow Gamepad for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x0313}, {0x0E6F, 0x0314}, {0x0E6F, 0x0338} } };
HOST_CONTROLLER(PDP_Afterglow_Prismatic_Wired_Controller) { "PDP Afterglow Prismatic Wired Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02B3} } };

HOST_CONTROLLER(PDP_Afterglow_Wave_Nintendo_Switch_Controller) {
    .name = "PDP Afterglow Wave Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x10F5, 0x018F} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PDP_Afterglow_Wave_Wired_Wireless_Controller_for_Switch) { "PDP Afterglow Wave Wired/Wireless Controller for Switch", HostProtocol::HID, { {0x0E6F, 0x018B} } };
HOST_CONTROLLER(PDP_Afterglow_Xbox_One_Controller) { "PDP Afterglow Xbox One Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02B8} } };
HOST_CONTROLLER(PDP_Battlefield_4_Gamepad) { "PDP Battlefield 4 Gamepad", HostProtocol::Xbox360, { {0x0E6F, 0x0133} } };
HOST_CONTROLLER(PDP_Black_Camo_Xbox_Series_Controller) { "PDP Black Camo Xbox Series Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02D7} } };
HOST_CONTROLLER(PDP_Camo_Wired_Controller) { "PDP Camo Wired Controller", HostProtocol::XboxOne, { {0x0E6F, 0x0261} } };
HOST_CONTROLLER(PDP_Camo_Wired_Controller_for_Xbox_One) { "PDP Camo Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0161} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Arctic_White) { "PDP Deluxe Wired Controller for Xbox One - Arctic White", HostProtocol::XboxOne, { {0x0E6F, 0x02C7} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Crimson_Red) { "PDP Deluxe Wired Controller for Xbox One - Crimson Red", HostProtocol::XboxOne, { {0x0E6F, 0x02C6} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Ember_Orange) { "PDP Deluxe Wired Controller for Xbox One - Ember Orange", HostProtocol::XboxOne, { {0x0E6F, 0x02C4} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Midnight_Blue) { "PDP Deluxe Wired Controller for Xbox One - Midnight Blue", HostProtocol::XboxOne, { {0x0E6F, 0x02BF} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Raven_Black) { "PDP Deluxe Wired Controller for Xbox One - Raven Black", HostProtocol::XboxOne, { {0x0E6F, 0x02BE} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Royal_Purple) { "PDP Deluxe Wired Controller for Xbox One - Royal Purple", HostProtocol::XboxOne, { {0x0E6F, 0x02C5} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Stealth_Series_Ghost_White) { "PDP Deluxe Wired Controller for Xbox One - Stealth Series Ghost White", HostProtocol::XboxOne, { {0x0E6F, 0x02C1} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Stealth_Series_Phantasm_Red) { "PDP Deluxe Wired Controller for Xbox One - Stealth Series Phantasm Red", HostProtocol::XboxOne, { {0x0E6F, 0x02C9} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Stealth_Series_Phantom_Black) { "PDP Deluxe Wired Controller for Xbox One - Stealth Series Phantom Black", HostProtocol::XboxOne, { {0x0E6F, 0x02C0} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Stealth_Series_Revenant_Blue) { "PDP Deluxe Wired Controller for Xbox One - Stealth Series Revenant Blue", HostProtocol::XboxOne, { {0x0E6F, 0x02C2} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Stealth_Series_Specter_Violet) { "PDP Deluxe Wired Controller for Xbox One - Stealth Series Specter Violet", HostProtocol::XboxOne, { {0x0E6F, 0x02CA} } };
HOST_CONTROLLER(PDP_Deluxe_Wired_Controller_for_Xbox_One_Verdant_Green) { "PDP Deluxe Wired Controller for Xbox One - Verdant Green", HostProtocol::XboxOne, { {0x0E6F, 0x02C3} } };
HOST_CONTROLLER(PDP_EA_Sports_Controller) { "PDP EA Sports Controller", HostProtocol::Xbox360, { {0x0E6F, 0x0131} } };
HOST_CONTROLLER(PDP_Face_Off_Gamepad_for_Xbox_One) { "PDP Face-Off Gamepad for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x013B} } };
HOST_CONTROLLER(PDP_Fallout_4_Vault_Boy_Wired_Controller_for_Xbox_One) { "PDP Fallout 4 Vault Boy Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x015B} } };

HOST_CONTROLLER(PDP_Fightpad_Pro_GameCube_Controller) {
    .name = "PDP Fightpad Pro GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0185} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(PDP_GAMEware_Wired_Controller_Xbox_One) { "PDP GAMEware Wired Controller Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x02B5} } };
HOST_CONTROLLER(PDP_Halo_Wars_2_Official_Face_Off_Wired_Controller_for_Xbox_One) { "PDP Halo Wars 2 Official Face-Off Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0167} } };
HOST_CONTROLLER(PDP_INJUSTICE_FightPad_for_Xbox_360) { "PDP INJUSTICE FightPad for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x0127} } };
HOST_CONTROLLER(PDP_INJUSTICE_FightStick_for_Xbox_360) { "PDP INJUSTICE FightStick for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x0125} } };
HOST_CONTROLLER(PDP_Kingdom_Hearts_Controller) { "PDP Kingdom Hearts Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02C8} } };
HOST_CONTROLLER(PDP_Legendary_Collection_Deliverer_of_Truth) { "PDP Legendary Collection: Deliverer of Truth", HostProtocol::XboxOne, { {0x0E6F, 0x0163} } };
HOST_CONTROLLER(PDP_MK_X_Fight_Pad_for_Xbox_One) { "PDP MK X Fight Pad for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0145} } };
HOST_CONTROLLER(PDP_MK_X_Fight_Stick_for_Xbox_360) { "PDP MK X Fight Stick for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x0143} } };
HOST_CONTROLLER(PDP_Marvel_Controller_for_Xbox_360) { "PDP Marvel Controller for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x0147} } };
HOST_CONTROLLER(PDP_Mass_Effect_Andromeda_Official_Wired_Controller_for_Xbox_One) { "PDP Mass Effect: Andromeda Official Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0166} } };
HOST_CONTROLLER(PDP_Metallic_Wired_Controller_for_Xbox_One) { "PDP Metallic Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x015F} } };
HOST_CONTROLLER(PDP_Mirrors_Edge_Wired_Controller_for_Xbox_One) { "PDP Mirror's Edge Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x015D} } };
HOST_CONTROLLER(PDP_Mortal_Kombat_25_Anniversary_Edition_Stick_Xbox_One) { "PDP Mortal Kombat 25 Anniversary Edition Stick (Xbox One)", HostProtocol::XboxOne, { {0x0E6F, 0x0206} } };
HOST_CONTROLLER(PDP_NFL_Official_Face_Off_Wired_Controller_for_Xbox_One) { "PDP NFL Official Face-Off Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0160} } };
HOST_CONTROLLER(PDP_One_Handed_Joystick_Adaptive_Controller) { "PDP One-Handed Joystick Adaptive Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02B6} } };

HOST_CONTROLLER(PDP_PS3_Versus_Fighting) {
    .name = "PDP PS3 Versus Fighting",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0109} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(PDP_Play_Wired_Controller_for_Xbox_One) { "PDP @Play Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x015C} } };
HOST_CONTROLLER(PDP_RC_Gamepad_for_Xbox_One) { "PDP RC Gamepad for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0346}, {0x0E6F, 0x0446} } };
HOST_CONTROLLER(PDP_Raven_Black_Xbox_One_Controller) { "PDP Raven Black Xbox One Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02A7} } };

HOST_CONTROLLER(PDP_Realmz_Nintendo_Switch_Controller) {
    .name = "PDP Realmz Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0189} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(PDP_Rock_Candy_Gamepad_for_Xbox_360) { "PDP Rock Candy Gamepad for Xbox 360", HostProtocol::Xbox360, { {0x0E6F, 0x021F} } };
HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One) { "PDP Rock Candy Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0246} } };
HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One_Aqualime) { "PDP Rock Candy Wired Controller for Xbox One - Aqualime", HostProtocol::XboxOne, { {0x0E6F, 0x02CF} } };
HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One_Blu_merang) { "PDP Rock Candy Wired Controller for Xbox One - Blu-merang", HostProtocol::XboxOne, { {0x0E6F, 0x02CD} } };
HOST_CONTROLLER(PDP_Rock_Candy_Wired_Controller_for_Xbox_One_Cranblast) { "PDP Rock Candy Wired Controller for Xbox One - Cranblast", HostProtocol::XboxOne, { {0x0E6F, 0x02CE} } };
HOST_CONTROLLER(PDP_Titanfall_2_Official_Wired_Controller_for_Xbox_One) { "PDP Titanfall 2 Official Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0165} } };
HOST_CONTROLLER(PDP_Victrix_Pro_Fight_Stick) { "PDP Victrix Pro Fight Stick", HostProtocol::XboxOne, { {0x0E6F, 0x0205} } };
HOST_CONTROLLER(PDP_Wired_Controller) { "PDP Wired Controller", HostProtocol::XboxOne, { {0x0E6F, 0x0262} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One) { "PDP Wired Controller for Xbox One", HostProtocol::XboxOne, { {0x0E6F, 0x0162} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Arctic_White) { "PDP Wired Controller for Xbox One - Arctic White", HostProtocol::XboxOne, { {0x0E6F, 0x02A3}, {0x0E6F, 0x02B1} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Crimson_Red) { "PDP Wired Controller for Xbox One - Crimson Red", HostProtocol::XboxOne, { {0x0E6F, 0x02A2}, {0x0E6F, 0x02AB} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Ember_Orange) { "PDP Wired Controller for Xbox One - Ember Orange", HostProtocol::XboxOne, { {0x0E6F, 0x02AC} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Midnight_Blue) { "PDP Wired Controller for Xbox One - Midnight Blue", HostProtocol::XboxOne, { {0x0E6F, 0x02A0}, {0x0E6F, 0x02A9} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Raven_Black) { "PDP Wired Controller for Xbox One - Raven Black", HostProtocol::XboxOne, { {0x0E6F, 0x02B0} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Red_Camo) { "PDP Wired Controller for Xbox One - Red Camo", HostProtocol::XboxOne, { {0x0E6F, 0x02D5} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Royal_Purple) { "PDP Wired Controller for Xbox One - Royal Purple", HostProtocol::XboxOne, { {0x0E6F, 0x02BD} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Ghost_White) { "PDP Wired Controller for Xbox One - Stealth Series Ghost White", HostProtocol::XboxOne, { {0x0E6F, 0x02A5}, {0x0E6F, 0x02AE} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Phantom_Black) { "PDP Wired Controller for Xbox One - Stealth Series Phantom Black", HostProtocol::XboxOne, { {0x0E6F, 0x02A4}, {0x0E6F, 0x02AD} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Revenant_Blue) { "PDP Wired Controller for Xbox One - Stealth Series Revenant Blue", HostProtocol::XboxOne, { {0x0E6F, 0x02A6}, {0x0E6F, 0x02AF} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Stealth_Series_Specter_Violet) { "PDP Wired Controller for Xbox One - Stealth Series Specter Violet", HostProtocol::XboxOne, { {0x0E6F, 0x02CB} } };
HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Verdant_Green) { "PDP Wired Controller for Xbox One - Verdant Green", HostProtocol::XboxOne, { {0x0E6F, 0x02A1}, {0x0E6F, 0x02AA} } };
HOST_CONTROLLER(PDP_Xbox_360_Controller) { "PDP Xbox 360 Controller", HostProtocol::Xbox360, { {0x0E6F, 0x0159}, {0x0E6F, 0x0315}, {0x0E6F, 0x0501}, {0x0E6F, 0x1414} } };
HOST_CONTROLLER(PDP_Xbox_360_Versus_Fighting) { "PDP Xbox 360 Versus Fighting", HostProtocol::Xbox360, { {0x1BAD, 0xF904} } };
HOST_CONTROLLER(PDP_Xbox_Atomic) { "PDP Xbox Atomic", HostProtocol::Xbox360, { {0x0E6F, 0x02F1} } };
HOST_CONTROLLER(PDP_Xbox_Controller) { "PDP Xbox Controller", HostProtocol::XboxOne, { {0x0E6F, 0x0152} } };
HOST_CONTROLLER(PDP_Xbox_One_Controller) { "PDP Xbox One Controller", HostProtocol::XboxOne, { {0x0E6F, 0x013A}, {0x0E6F, 0x02A8}, {0x0E6F, 0x02B2} } };
HOST_CONTROLLER(PDP_Xbox_Series_Controller) { "PDP Xbox Series Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02D8} } };
HOST_CONTROLLER(PDP_Xbox_Series_Kinetic_Controller) { "PDP Xbox Series Kinetic Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02EF} } };
HOST_CONTROLLER(PDP_Xbox_Series_X_Midnight_Blue) { "PDP Xbox Series X Midnight Blue", HostProtocol::XboxOne, { {0x0E6F, 0x02D9} } };
HOST_CONTROLLER(Rock_Candy_Controller) { "Rock Candy Controller", HostProtocol::Xbox360, { {0x24C6, 0xFAFE} } };

HOST_CONTROLLER(Rock_Candy_Nintendo_Switch_Controller) {
    .name = "Rock Candy Nintendo Switch Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0187} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Rock_Candy_PS3_Controller_0E6F_011E) {
    .name = "Rock Candy PS3 Controller (0E6F:011E)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x011E}, {0x0E6F, 0x012F} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Rock_Candy_PS3_Controller_0E6F_0128) {
    .name = "Rock Candy PS3 Controller (0E6F:0128)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0128} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Rock_Candy_Xbox_360) { "Rock Candy (Xbox 360)", HostProtocol::Xbox360, { {0x0E6F, 0x011F} } };
HOST_CONTROLLER(Rock_Candy_Xbox_One) { "Rock Candy (Xbox One)", HostProtocol::XboxOne, { {0x0E6F, 0x0146} } };

HOST_CONTROLLER(Saffun_Controller) {
    .name = "Saffun Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x1113} },
    .mapping =
        "a:b2,b:b3,x:b1,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Unico_MVS_Mini_Pad) {
    .name = "Unico MVS Mini Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x1112} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Victrix_Gambit_Tournament_Controller) { "Victrix Gambit Tournament Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02D6} } };
HOST_CONTROLLER(Victrix_PS4_Pro_Fightstick) { "Victrix PS4 Pro Fightstick", HostProtocol::PS4, { {0x0E6F, 0x0203}, {0x0E6F, 0x0207} } };
HOST_CONTROLLER(Victrix_Pro_FS_PS4) { "Victrix Pro FS (PS4)", HostProtocol::PS4, { {0x0E6F, 0x020A} } };
HOST_CONTROLLER(Victrix_Pro_FS_PS5) { "Victrix Pro FS (PS5)", HostProtocol::PS5, { {0x0E6F, 0x0209} } };
HOST_CONTROLLER(XGear) { "XGear", HostProtocol::XboxOriginal, { {0x0E6F, 0x0003} } };
