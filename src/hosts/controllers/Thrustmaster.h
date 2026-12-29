#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Dual_Power) { "Dual Power", HostProtocol::XboxOriginal, { {0x044F, 0x0F07} } };

HOST_CONTROLLER(Dual_Power_3) {
    .name = "Dual Power 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB312} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Dual_Trigger) {
    .name = "Dual Trigger",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB320} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Rumble_Force) {
    .name = "Rumble Force",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD001} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Score_A) {
    .name = "Score A",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB328} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(T16000M) {
    .name = "T16000M",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB10A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b9,righttrigger:b7,"
        "back:b12,start:b10,guide:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(TWCS_Throttle) {
    .name = "TWCS Throttle",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB687} },
    .mapping =
        "lefttrigger:-a5,righttrigger:+a5,"
        "leftstick:b5,"
        "dpup:b6,dpdown:b8,dpleft:b9,dpright:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Thrustmaster_Dual_Analog_4) {
    .name = "Thrustmaster Dual Analog 4",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB315} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_Dual_Trigger_PlayStation_Controller) {
    .name = "Thrustmaster Dual Trigger PlayStation Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB323} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Thrustmaster_FGT_Rumble) {
    .name = "Thrustmaster FGT Rumble",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB655} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a1~,righttrigger:a2~,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,paddle1:b7,paddle2:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0",
};

HOST_CONTROLLER(Thrustmaster_Ferrari_458_Racing_Wheel) { "Thrustmaster Ferrari 458 Racing Wheel", HostProtocol::Xbox360, { {0x24C6, 0x5B03} } };
HOST_CONTROLLER(Thrustmaster_Ferrari_Italia_458_Racing_Wheel) { "Thrustmaster Ferrari Italia 458 Racing Wheel", HostProtocol::Xbox360, { {0x24C6, 0x5B00} } };

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Analog_2) {
    .name = "Thrustmaster Firestorm Dual Analog 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB303} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b8,righttrigger:b9,"
        "leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Power_044F_B300) {
    .name = "Thrustmaster Firestorm Dual Power (044F:B300)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB300} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b9,start:b10,leftstick:b11,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_Firestorm_Dual_Power_044F_B304) {
    .name = "Thrustmaster Firestorm Dual Power (044F:B304)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB304} },
    .mapping =
        "a:b0,b:b2,x:b1,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_GP_XID) { "Thrustmaster GP XID", HostProtocol::Xbox360, { {0x044F, 0xB326} } };

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D003) {
    .name = "Thrustmaster Run N Drive (044F:D003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD003} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:-a3,righttrigger:-a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,paddle1:b6,paddle2:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D008) {
    .name = "Thrustmaster Run N Drive (044F:D008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Thrustmaster_Run_N_Drive_044F_D009) {
    .name = "Thrustmaster Run N Drive (044F:D009)",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD009} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_T_Flight_Hotas_4) { "Thrustmaster T-Flight Hotas 4", HostProtocol::PS4, { {0x044F, 0xB67B} } };

HOST_CONTROLLER(Thrustmaster_T_Mini) {
    .name = "Thrustmaster T-Mini",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xD007} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Thrustmaster_eSwap_PRO_Controller_Xbox) { "Thrustmaster eSwap PRO Controller Xbox", HostProtocol::XboxOne, { {0x044F, 0xD012} } };
HOST_CONTROLLER(Thrustmaster_eSwap_Pro_Controller) { "Thrustmaster eSwap Pro Controller", HostProtocol::PS4, { {0x044F, 0xD00E} } };
