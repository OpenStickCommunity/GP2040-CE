#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Arcade_Fightstick_F300) {
    .name = "Arcade Fightstick F300",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1830} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(DragonRise_GameCube_Adapter) {
    .name = "DragonRise GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1846} },
    .mapping =
        "a:b4,b:b0,x:b8,y:b12,rightshoulder:b28,lefttrigger:a12,righttrigger:a16,"
        "start:b36,"
        "dpup:b48,dpdown:b56,dpleft:b60,dpright:b52,"
        "leftx:a0,lefty:a4,rightx:a20,righty:a8",
};

HOST_CONTROLLER(DragonRise_GameCube_Controller) {
    .name = "DragonRise GameCube Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1847} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(DragonRise_Generic_USB_Gamepad_0006) {
    .name = "DragonRise Generic USB Gamepad (0006)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0006} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(DragonRise_Mega_Drive_Controller_0079_1824) {
    .name = "DragonRise Mega Drive Controller (0079:1824)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1824} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(DragonRise_Mega_Drive_Controller_0079_18AE) {
    .name = "DragonRise Mega Drive Controller (0079:18AE)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x18AE} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,rightshoulder:b6,righttrigger:b2,"
        "back:b7,start:b9,"
        "dpup:b2,dpdown:b14,dpleft:b15,dpright:b13",
    .windowsAxes = true,
};

HOST_CONTROLLER(DragonRise_PC_Controller) {
    .name = "DragonRise PC Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0122} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(DragonRise_Retro_Controller) {
    .name = "DragonRise Retro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0011} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};

HOST_CONTROLLER(DragonRise_Super_Famicom_Controller) {
    .name = "DragonRise Super Famicom Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1804} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b33,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(DragonRise_USB_Controller) {
    .name = "DragonRise USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x000A} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(DragonRise_Xbox_360_Controller) {
    .name = "DragonRise Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0079, 0x1832},
        {0x0079, 0x1874},
        {0x0079, 0x187C},
        {0x0079, 0x187F},
        {0x0079, 0x1883},
        {0x0079, 0x188E},
        {0x0079, 0x189C},
        {0x0079, 0x18D3},
    },
};

HOST_CONTROLLER(DragonRise_Xbox_Controller) { "DragonRise Xbox Controller", HostProtocol::XboxOne, { {0x0079, 0x18A1} } };

HOST_CONTROLLER(King_PS3_Controller) {
    .name = "King PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x0002} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(NEXiLUX_GameCube_Adapter) {
    .name = "NEXiLUX GameCube Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1845} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,rightshoulder:b7,lefttrigger:a3,righttrigger:a4,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(Rapoo_Gamepad) {
    .name = "Rapoo Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x188F} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(ZDT_Android_Controller) {
    .name = "ZDT Android Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x184F} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
