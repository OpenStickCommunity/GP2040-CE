#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_3DO_Adapter) {
    .name = "Raphnet 3DO Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0023}, {0x289B, 0x0069} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b5,"
        "back:b4,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Dreamcast_Adapter_289B_0008) {
    .name = "Raphnet Dreamcast Adapter (289B:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0008} },
    .mapping =
        "a:b2,b:b1,x:b10,y:b9,lefttrigger:a2,righttrigger:a3,"
        "start:b3,"
        "dpup:b4,dpdown:b5,dpleft:b6,dpright:b7,"
        "leftx:a0,righty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Dreamcast_Adapter_289B_00D0) {
    .name = "Raphnet Dreamcast Adapter (289B:00D0)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x00D0} },
    .mapping =
        "a:b1,b:b0,x:b5,y:b4,lefttrigger:+a5,righttrigger:+a2,"
        "start:b3,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Dual_NES_Adapter) {
    .name = "Raphnet Dual NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0042} },
    .mapping =
        "a:b0,b:b1,"
        "back:b2,start:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Raphnet_GC_and_N64_Adapter_1740_057F) {
    .name = "Raphnet GC and N64 Adapter (1740:057F)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1740, 0x057F} },
    .mapping =
        "a:b5,b:b3,x:b4,y:b2,leftshoulder:b6,rightshoulder:b7,lefttrigger:-a4,righttrigger:-a5,"
        "back:b8,start:b1,"
        "dpup:b9,dpdown:b10,dpleft:b12,dpright:b11,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Raphnet_GC_and_N64_Adapter_289B_0032) {
    .name = "Raphnet GC and N64 Adapter (289B:0032)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0032}, {0x289B, 0x0060} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Raphnet_GameCube_Adapter_289B_0062) {
    .name = "Raphnet GameCube Adapter (289B:0062)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0062} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_GameCube_Adapter_289B_0065) {
    .name = "Raphnet GameCube Adapter (289B:0065)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0065} },
    .mapping =
        "a:b0,b:b7,x:b1,y:b8,rightshoulder:b2,lefttrigger:b4,righttrigger:b5,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Raphnet_Jaguar_Adapter) {
    .name = "Raphnet Jaguar Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0018} },
    .mapping =
        "a:b2,b:b1,x:b11,y:b12,leftshoulder:b13,rightshoulder:b0,lefttrigger:b8,righttrigger:b10,"
        "back:b4,start:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_N64_Adapter) {
    .name = "Raphnet N64 Adapter",
    .protocol = HostProtocol::HID,
    .ids = {
        {0x289B, 0x003C},
        {0x289B, 0x0061},
        {0x289B, 0x0063},
        {0x289B, 0x0064},
    },
    .mapping =
        "a:b0,b:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b2,"
        "start:b3,"
        "dpup:b10,dpdown:b11,dpleft:b12,dpright:b13,"
        "leftx:a0,lefty:a1,+rightx:b9,-rightx:b8,+righty:b7,-righty:b6",
};

HOST_CONTROLLER(Raphnet_NES_Adapter) {
    .name = "Raphnet NES Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0002} },
    .mapping =
        "a:b7,b:b6,"
        "back:b5,start:b4,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_PlayStation_Adapter) {
    .name = "Raphnet PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0044} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b5,start:b4,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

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

HOST_CONTROLLER(Raphnet_Saturn) {
    .name = "Raphnet Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0043} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "start:b8,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Saturn_Adapter_2_0) {
    .name = "Raphnet Saturn Adapter 2.0",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0005} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Vectrex_Adapter) {
    .name = "Raphnet Vectrex Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x001E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Wii_Classic_Adapter_289B_002B) {
    .name = "Raphnet Wii Classic Adapter (289B:002B)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x002B}, {0x289B, 0x002C} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b3,guide:b10,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Raphnet_Wii_Classic_Adapter_289B_0080) {
    .name = "Raphnet Wii Classic Adapter (289B:0080)",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x0080} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b2,start:b3,guide:b10,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
