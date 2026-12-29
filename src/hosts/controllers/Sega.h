#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sega_Genesis_Mini_3B_Controller) {
    .name = "Sega Genesis Mini 3B Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0025} },
    .mapping =
        "a:b2,b:b1,righttrigger:b5,"
        "start:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};

HOST_CONTROLLER(Sega_Multi_Controller) {
    .name = "Sega Multi Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0xE686} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:a2,rightshoulder:b5,lefttrigger:a3,righttrigger:b2,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sega_Saturn_Adapter) {
    .name = "Sega Saturn Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0500, 0x9B28} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sega_Saturn_Controller_0773_0106) {
    .name = "Sega Saturn Controller (0773:0106)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0773, 0x0106} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sega_Saturn_Controller_F000_0008) {
    .name = "Sega Saturn Controller (F000:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0xF000, 0x0008} },
    .mapping =
        "a:b1,b:b2,x:b5,y:b6,rightshoulder:b7,righttrigger:b3,"
        "start:b0,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
