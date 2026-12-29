#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Onza_CE) { "Onza CE", HostProtocol::Xbox360, { {0x1689, 0xFD01} } };
HOST_CONTROLLER(Razer_Atrox_Arcade_Stick_Xbox_360) { "Razer Atrox Arcade Stick (Xbox 360)", HostProtocol::Xbox360, { {0x24C6, 0x5000} } };
HOST_CONTROLLER(Razer_Atrox_Arcade_Stick_Xbox_One) { "Razer Atrox Arcade Stick (Xbox One)", HostProtocol::XboxOne, { {0x1532, 0x0A00} } };
HOST_CONTROLLER(Razer_Huntsman_V3_Pro) { "Razer Huntsman V3 Pro", HostProtocol::Xbox360, { {0x1532, 0x02A6} } };

HOST_CONTROLLER(Razer_Hydra) {
    .name = "Razer Hydra",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0300} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,righttrigger:a2,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Razer_Kishi) {
    .name = "Razer Kishi",
    .protocol = HostProtocol::HID,
    .ids = { {0x27F8, 0x0BBF} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Kitsune) { "Razer Kitsune", HostProtocol::PS5, { {0x1532, 0x1012} } };
HOST_CONTROLLER(Razer_Onza) { "Razer Onza", HostProtocol::Xbox360, { {0x1BAD, 0xFD01} } };
HOST_CONTROLLER(Razer_Onza_TE) { "Razer Onza TE", HostProtocol::Xbox360, { {0x1689, 0xFD00}, {0x1BAD, 0xFD00} } };

HOST_CONTROLLER(Razer_Panthera_PS3) {
    .name = "Razer Panthera (PS3)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0402} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Panthera_PS4) { "Razer Panthera (PS4)", HostProtocol::PS4, { {0x1532, 0x0401} } };
HOST_CONTROLLER(Razer_Panthera_Evo) { "Razer Panthera Evo", HostProtocol::PS4, { {0x1532, 0x1008} } };
HOST_CONTROLLER(Razer_Raiju) { "Razer Raiju", HostProtocol::PS4, { {0x1532, 0x1000} } };

HOST_CONTROLLER(Razer_Raiju_Mobile_1532_0705) {
    .name = "Razer Raiju Mobile (1532:0705)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0705} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b21,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Raiju_Mobile_1532_0707) {
    .name = "Razer Raiju Mobile (1532:0707)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0707} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Razer_Raiju_TE) { "Razer Raiju TE", HostProtocol::PS4, { {0x1532, 0x1007}, {0x1532, 0x100A} } };
HOST_CONTROLLER(Razer_Raiju_UE) { "Razer Raiju UE", HostProtocol::PS4, { {0x1532, 0x1004}, {0x1532, 0x1009} } };
HOST_CONTROLLER(Razer_Raiju_V3_Pro_1532_1024) { "Razer Raiju V3 Pro (1532:1024)", HostProtocol::PS5, { {0x1532, 0x1024} } };
HOST_CONTROLLER(Razer_Raiju_V3_Pro_1532_1026) { "Razer Raiju V3 Pro (1532:1026)", HostProtocol::PS5, { {0x1532, 0x1026} } };
HOST_CONTROLLER(Razer_Raion_PS4_Fightpad) { "Razer Raion PS4 Fightpad", HostProtocol::PS4, { {0x1532, 0x1100} } };
HOST_CONTROLLER(Razer_Sabertooth) { "Razer Sabertooth", HostProtocol::Xbox360, { {0x1689, 0xFE00}, {0x24C6, 0x5D04} } };

HOST_CONTROLLER(Razer_Serval) {
    .name = "Razer Serval",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0900} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b9,rightstick:b10,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Wildcat) { "Razer Wildcat", HostProtocol::XboxOne, { {0x1532, 0x0A03} } };
HOST_CONTROLLER(Razer_Wolverine) { "Razer Wolverine", HostProtocol::XboxOne, { {0x1532, 0x0A14} } };
HOST_CONTROLLER(Razer_Wolverine_PS5_Controller) { "Razer Wolverine PS5 Controller", HostProtocol::PS5, { {0x1532, 0x100B} } };
HOST_CONTROLLER(Razer_Wolverine_Tournament_Edition) { "Razer Wolverine Tournament Edition", HostProtocol::XboxOne, { {0x1532, 0x0A15} } };
HOST_CONTROLLER(Razer_Wolverine_V2_Pro_Wireless) { "Razer Wolverine V2 Pro (Wireless)", HostProtocol::PS5, { {0x1532, 0x100C} } };
HOST_CONTROLLER(Razer_Wolverine_V2_Xbox_Controller) { "Razer Wolverine V2 Xbox Controller", HostProtocol::Xbox360, { {0x1532, 0x0A29} } };
