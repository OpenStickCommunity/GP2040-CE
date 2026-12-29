#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries) {
    .name = "SteelSeries",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1419} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,lefttrigger:b6,righttrigger:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(SteelSeries_Free) {
    .name = "SteelSeries Free",
    .protocol = HostProtocol::HID,
    .ids = { {0x1038, 0x1412} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b12,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(SteelSeries_Nimbus) {
    .name = "SteelSeries Nimbus",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1420}, {0x1038, 0x1420} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "guide:b12,"
        "dpup:b8,dpdown:b9,dpleft:b11,dpright:b10,"
        "leftx:a0,lefty:a1~,rightx:a2,righty:a3~",
};

HOST_CONTROLLER(SteelSeries_Nimbus_Cloud) {
    .name = "SteelSeries Nimbus Cloud",
    .protocol = HostProtocol::HID,
    .ids = { {0x1038, 0x1441} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b15,paddle1:b5,paddle2:b2,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(SteelSeries_Nimbus_Stratus_XL) { "SteelSeries Nimbus/Stratus XL", HostProtocol::Xbox360, { {0x1038, 0xB360} } };

HOST_CONTROLLER(SteelSeries_Stratus_Duo_HID) {
    .name = "SteelSeries Stratus Duo (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1431} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(SteelSeries_Stratus_Duo_Xbox_360) { "SteelSeries Stratus Duo (Xbox 360)", HostProtocol::Xbox360, { {0x1038, 0x1430}, {0x1038, 0x1431} } };

HOST_CONTROLLER(SteelSeries_Stratus_XL_0111_1417) {
    .name = "SteelSeries Stratus XL (0111:1417)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0111, 0x1417} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "start:b12,"
        "dpup:b8,dpdown:b9,dpleft:b11,dpright:b10,"
        "leftx:a0,lefty:a1~,rightx:a2,righty:a3~",
};

HOST_CONTROLLER(SteelSeries_Stratus_XL_1038_1418) {
    .name = "SteelSeries Stratus XL (1038:1418)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1038, 0x1418} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b18,start:b9,leftstick:b10,rightstick:b11,guide:b19,"
        "dpup:b12,dpdown:b13,dpleft:b14,dpright:b15,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
