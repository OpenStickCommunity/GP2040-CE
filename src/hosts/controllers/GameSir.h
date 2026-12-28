#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameSir_Cyclone_2) { "GameSir Cyclone 2", HostProtocol::Xbox360, { {0x3537, 0x100B} } };

HOST_CONTROLLER(GameSir_G3) {
    .name = "GameSir G3",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x033D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameSir_G3w_05AC_055B) {
    .name = "GameSir G3w (05AC:055B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x055B} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G3w_20BC_5500) {
    .name = "GameSir G3w (20BC:5500)",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x5500} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G4_05AC_022D) {
    .name = "GameSir G4 (05AC:022D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x022D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameSir_G4_05AC_044D) {
    .name = "GameSir G4 (05AC:044D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x044D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameSir_G4_Pro) {
    .name = "GameSir G4 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x8555, 0x061B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G5) {
    .name = "GameSir G5",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x057A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b16,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G7_Pro_HID) {
    .name = "GameSir G7 Pro (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1022} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_G7_Pro_Xbox_One) { "GameSir G7 Pro (Xbox One)", HostProtocol::XboxOne, { {0x3537, 0x109C} } };

HOST_CONTROLLER(GameSir_K1) {
    .name = "GameSir K1",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1058} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_Kaleid_Flux) {
    .name = "GameSir Kaleid Flux",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1097} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_Nova_Lite) {
    .name = "GameSir Nova Lite",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1041} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_T3_2_02) {
    .name = "GameSir T3 2.02",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x061A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_T4_Kaleid) { "GameSir T4 Kaleid", HostProtocol::Xbox360, { {0x3537, 0x1004} } };

HOST_CONTROLLER(GameSir_T4w) {
    .name = "GameSir T4w",
    .protocol = HostProtocol::HID,
    .ids = { {0x20BC, 0x5656} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_Tegenaria_Lite) {
    .name = "GameSir Tegenaria Lite",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1094} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(GameSir_X4A_Xbox_Controller) { "GameSir X4A Xbox Controller", HostProtocol::Xbox360, { {0x3537, 0x1104} } };

HOST_CONTROLLER(GameSir_X5_Lite) {
    .name = "GameSir X5 Lite",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1116} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(GameSir_Xbox_360_Controller) { "GameSir Xbox 360 Controller", HostProtocol::Xbox360, { {0x3537, 0x103E} } };
