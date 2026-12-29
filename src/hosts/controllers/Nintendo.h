#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_GameCube_Controller_Adapter) { "Nintendo GameCube Controller Adapter", HostProtocol::GameCubeAdapter, { {0x057E, 0x0337} } };

HOST_CONTROLLER(Nintendo_Switch) {
    .name = "Nintendo Switch",
    .protocol = HostProtocol::HID,
    .ids = { {0x11EC, 0xA7E1} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Nintendo_Switch_Online_N64_Controller) { "Nintendo Switch Online N64 Controller", HostProtocol::SwitchPro, { {0x057E, 0x2019} } };
HOST_CONTROLLER(Nintendo_Switch_Online_SNES_Controller) { "Nintendo Switch Online SNES Controller", HostProtocol::SwitchPro, { {0x057E, 0x2017} } };
HOST_CONTROLLER(Nintendo_Switch_Online_Sega_Genesis_Controller) { "Nintendo Switch Online Sega Genesis Controller", HostProtocol::SwitchPro, { {0x057E, 0x201E} } };
HOST_CONTROLLER(Nintendo_Switch_Pro_Controller) { "Nintendo Switch Pro Controller", HostProtocol::SwitchPro, { {0x057E, 0x2009} } };
