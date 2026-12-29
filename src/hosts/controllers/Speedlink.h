#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Speedlink_6555) {
    .name = "Speedlink 6555",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0802} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:-a4,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Speedlink_6566) {
    .name = "Speedlink 6566",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A34, 0x0809} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Speedlink_Competition_Pro) {
    .name = "Speedlink Competition Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0738, 0x2217} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Speedlink_Strike_FX_0E8F_0008) {
    .name = "Speedlink Strike FX (0E8F:0008)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x0008} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Speedlink_Strike_FX_0E8F_3075) {
    .name = "Speedlink Strike FX (0E8F:3075)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x3075} },
    .mapping =
        "b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b1,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Speedlink_Torid) {
    .name = "Speedlink Torid",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C0, 0x9105} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
