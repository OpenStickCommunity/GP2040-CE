#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_SNES_Adapter_289B_0003) {
    .name = "Raphnet SNES Adapter (289B:0003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0003} },
    .mapping =
        "a:b0,b:b4,x:b1,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Raphnet_SNES_Adapter_289B_0026) {
    .name = "Raphnet SNES Adapter (289B:0026)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0026}, {0x289B, 0x002E}, {0x289B, 0x002F} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_SNES_Adapter_289B_0056) {
    .name = "Raphnet SNES Adapter (289B:0056)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0056} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Raphnet_SNES_Adapter_289B_0057) {
    .name = "Raphnet SNES Adapter (289B:0057)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0057} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
